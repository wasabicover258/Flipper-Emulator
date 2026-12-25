/* YouTube for the Flipper One in the Flipper Emulator.
 *
 * A TV-style front end: rows of videos with pictures (Music, Gaming, News, ...), a search
 * with an on-screen keyboard (or the PC keyboard), and playback with sound on the panel.
 * yt-dlp (run by Python 3 of the Flipper) finds the videos; the video is loaded into a
 * file and played while it loads, by the MP4 Player that is built into this program.
 *
 * Keys: arrows move, Ok opens/plays, Back goes back, Z or "Search" at the top searches.
 * While playing: Ok pause, Left/Right -10/+10 s, Up/Down volume, Back to the rows.
 *
 * SPDX-License-Identifier: MIT
 */
#define MP4_EMBED
#include "../mp4-player/mp4player.c"
#include <fcntl.h>
#include <signal.h>
#include <sys/wait.h>
#include <poll.h>

#undef VERSION
#define VERSION "1.1"
#define MAXI 16
#define MAXR 12
#define TW 76
#define TH 43
#define BIGW 112
#define BIGH 63

/* ---- a small JSON reader (enough for the helper's lines) ------------------------------- */
typedef struct J { int t; char *s; double n; struct J *k, *v, *next; } J; /* t: 's' 'n' 'o' 'a' 'b' 'z' */
static const char *jp;
static void jws(void) { while (*jp == ' ' || *jp == '\t' || *jp == '\r' || *jp == '\n') jp++; }
static J *jnew(int t) { J *j = calloc(1, sizeof *j); j->t = t; return j; }
static char *jstr(void) {
    size_t cap = 64, n = 0; char *o = malloc(cap);
    jp++;
    while (*jp && *jp != '"') {
        unsigned c = (unsigned char)*jp++;
        if (c == '\\') {
            char e = *jp++;
            if (e == 'n') c = ' '; else if (e == 't') c = ' '; else if (e == 'r' || e == 'b' || e == 'f') c = ' ';
            else if (e == 'u') {
                unsigned v = 0;
                for (int i = 0; i < 4 && *jp; i++) { char h = *jp++; v = v * 16 + (h <= '9' ? h - '0' : (h | 32) - 'a' + 10); }
                if (v >= 0xD800 && v < 0xDC00 && jp[0] == '\\' && jp[1] == 'u') { jp += 6; v = '?'; }
                if (n + 4 >= cap) o = realloc(o, cap *= 2);
                if (v < 0x80) o[n++] = (char)v;
                else if (v < 0x800) { o[n++] = (char)(0xC0 | (v >> 6)); o[n++] = (char)(0x80 | (v & 63)); }
                else { o[n++] = (char)(0xE0 | (v >> 12)); o[n++] = (char)(0x80 | ((v >> 6) & 63)); o[n++] = (char)(0x80 | (v & 63)); }
                continue;
            } else c = (unsigned char)e;
        }
        if (n + 2 >= cap) o = realloc(o, cap *= 2);
        o[n++] = (char)c;
    }
    if (*jp == '"') jp++;
    o[n] = 0;
    return o;
}
static J *jval(void) {
    jws();
    if (*jp == '"') { J *j = jnew('s'); j->s = jstr(); return j; }
    if (*jp == '{' || *jp == '[') {
        int obj = *jp == '{'; J *j = jnew(obj ? 'o' : 'a'), **tail = &j->k;
        jp++; jws();
        while (*jp && *jp != (obj ? '}' : ']')) {
            J *e = jnew('e');
            if (obj) { jws(); if (*jp != '"') break; J *key = jnew('s'); key->s = jstr(); e->k = key; jws(); if (*jp == ':') jp++; }
            e->v = jval(); *tail = e; tail = &e->next;
            jws(); if (*jp == ',') { jp++; jws(); }
        }
        if (*jp) jp++;
        return j;
    }
    if (!strncmp(jp, "true", 4)) { jp += 4; J *j = jnew('b'); j->n = 1; return j; }
    if (!strncmp(jp, "false", 5)) { jp += 5; return jnew('b'); }
    if (!strncmp(jp, "null", 4)) { jp += 4; return jnew('z'); }
    J *j = jnew('n'); char *e; j->n = strtod(jp, &e); if (e == jp) jp++; else jp = e; return j;
}
static void jfree(J *j) {
    if (!j) return;
    for (J *e = j->k, *nx; e; e = nx) { nx = e->next; if (e->t == 'e') { jfree(e->k); jfree(e->v); free(e); } else jfree(e); }
    free(j->s); free(j);
}
static J *jget(J *o, const char *key) {
    if (!o || o->t != 'o') return NULL;
    for (J *e = o->k; e; e = e->next) if (e->k && e->k->s && !strcmp(e->k->s, key)) return e->v;
    return NULL;
}
static const char *jgs(J *o, const char *key) { J *v = jget(o, key); return v && v->t == 's' ? v->s : ""; }
static double jgn(J *o, const char *key) { J *v = jget(o, key); return v && v->t == 'n' ? v->n : 0; }

/* ---- data ------------------------------------------------------------------------------ */
typedef struct {
    char id[12], title[160], channel[80];
    int dur; long long views;
    int has_thumb;
    uint8_t thumb[TH][TW];
} Item;
typedef struct {
    char name[48], query[96], msg[160];
    int state;            /* 0 not asked, 1 loading, 2 ready, 3 failed */
    Item items[MAXI]; int n, sel;
    float x, x_to;        /* horizontal scroll (pixels), eased */
} Row;
static Row rows[MAXR];
static int nrows, cur;   /* cur = -1: the Search button in the top bar */
static float yanim;      /* vertical slide when changing rows */

static const struct { const char *name, *q; } HOME_ROWS[] = {
    { "Music", "music hits" }, { "Gaming", "gaming highlights" }, { "News", "news today" },
    { "Science & Tech", "science technology explained" }, { "Funny", "funny videos" },
    { "Nature", "nature documentary short" }, { "Cooking", "easy recipes" }, { "Sports", "sports highlights" },
};

/* ---- the helper (Python + yt-dlp) ------------------------------------------------------ */
static pid_t hpid = -1;
static int hin = -1, hout = -1;
static char hbuf[1 << 20]; static size_t hlen;
static char fatal_msg[300];
static int helper_ok;
static char ytdlp_version[32];

static int helper_start(void) {
    const char *appdir = getenv("APPDIR");
    char script[1024], lib[1024], qjs[1024];
    const char *fake = getenv("YT_HELPER");
    snprintf(script, sizeof script, "%s", fake ? fake : "");
    if (!fake) snprintf(script, sizeof script, "%s/usr/share/youtube/yt-helper.py", appdir ? appdir : ".");
    snprintf(lib, sizeof lib, "%s/usr/lib/youtube/python", appdir ? appdir : ".");
    snprintf(qjs, sizeof qjs, "%s/usr/bin/qjs", appdir ? appdir : ".");
    int a[2], b[2];
    if (pipe(a) || pipe(b)) return -1;
    hpid = fork();
    if (hpid < 0) return -1;
    if (hpid == 0) {
        dup2(a[0], 0); dup2(b[1], 1);
        close(a[0]); close(a[1]); close(b[0]); close(b[1]);
        setenv("YT_LIB", lib, 0); setenv("YT_QJS", qjs, 0);
        setenv("PYTHONDONTWRITEBYTECODE", "1", 1);
        setenv("PYTHONIOENCODING", "utf-8", 1);
        unsetenv("PYTHONPATH"); unsetenv("PYTHONHOME");
        execlp("python3", "python3", "-X", "utf8", script, (char *)NULL);
        fprintf(stderr, "python3: %s\n", strerror(errno));
        printf("{\"ev\":\"fatal\",\"msg\":\"nopython\"}\n"); fflush(stdout);
        _exit(127);
    }
    close(a[0]); close(b[1]);
    hin = a[1]; hout = b[0];
    fcntl(hout, F_SETFL, fcntl(hout, F_GETFL) | O_NONBLOCK);
    signal(SIGPIPE, SIG_IGN);
    return 0;
}
static void helper_send(const char *fmt, ...) {
    char buf[1024]; va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    if (hin < 0) return;
    size_t n = strlen(buf); buf[n++] = '\n';
    if (write(hin, buf, n) < 0) ui_log("helper write: %s", strerror(errno));
}
/* JSON string for a request */
static void jquote(char *o, size_t cap, const char *s) {
    size_t n = 0;
    o[n++] = '"';
    for (; *s && n + 8 < cap; s++) {
        unsigned char c = (unsigned char)*s;
        if (c == '"' || c == '\\') { o[n++] = '\\'; o[n++] = (char)c; }
        else if (c < 32) o[n++] = ' ';
        else o[n++] = (char)c;
    }
    o[n++] = '"'; o[n] = 0;
}

/* ---- pictures -------------------------------------------------------------------------- */
static int decode_jpeg_gray(const char *path, uint8_t *dst, int w, int h) {
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    if (sz <= 0 || sz > 4 << 20) { fclose(f); return -1; }
    AVPacket *pkt = av_packet_alloc();
    if (av_new_packet(pkt, (int)sz) < 0) { fclose(f); av_packet_free(&pkt); return -1; }
    size_t got = fread(pkt->data, 1, (size_t)sz, f); fclose(f);
    int ok = -1;
    const AVCodec *c = avcodec_find_decoder(AV_CODEC_ID_MJPEG);
    AVCodecContext *ctx = c ? avcodec_alloc_context3(c) : NULL;
    AVFrame *fr = av_frame_alloc();
    if (got == (size_t)sz && ctx && avcodec_open2(ctx, c, NULL) == 0 && avcodec_send_packet(ctx, pkt) == 0 &&
        avcodec_receive_frame(ctx, fr) == 0) {
        /* YouTube pictures are 16:9; letterboxed 4:3 ones (default.jpg) are cut to 16:9 */
        int sw = fr->width, sh = fr->height, cy = 0;
        if (sh * 16 > sw * 9 + 8) { int nh = sw * 9 / 16; cy = (sh - nh) / 2; sh = nh; }
        {
            const uint8_t *src[4] = { fr->data[0] + (size_t)cy * fr->linesize[0], NULL, NULL, NULL };
            int sl[4] = { fr->linesize[0], 0, 0, 0 };
            /* only the brightness plane is needed for a gray picture */
            struct SwsContext *g = sws_getContext(sw, sh, AV_PIX_FMT_GRAY8, w, h, AV_PIX_FMT_GRAY8, SWS_AREA, NULL, NULL, NULL);
            uint8_t *d[4] = { dst, NULL, NULL, NULL }; int dl[4] = { w, 0, 0, 0 };
            if (g) { sws_scale(g, src, sl, 0, sh, d, dl); sws_freeContext(g); ok = 0; }
        }
    }
    av_frame_free(&fr); avcodec_free_context(&ctx); av_packet_free(&pkt);
    return ok;
}
static void blit_gray(int x, int y, int w, int h, const uint8_t *g) {
    for (int r = 0; r < h; r++) {
        int py = y + r; if (py < 0 || py >= UI_H) continue;
        for (int c = 0; c < w; c++) {
            int px = x + c; if (px < 0 || px >= UI_W) continue;
            uint8_t v = g[r * w + c];
            ui.fb[py][px][0] = ui.fb[py][px][1] = ui.fb[py][px][2] = v;
        }
    }
}
static char cache_dir[1024];
static void thumb_path(char *o, size_t n, const char *id) { snprintf(o, n, "%s/thumbs/%s.jpg", cache_dir, id); }

/* ---- the video being loaded ------------------------------------------------------------ */
/* part 0: picture (or picture and sound), part 1: sound when YouTube gives them apart */
static struct {
    char id[12], path[2][1100], msg[200], format[120];
    int active, failed, aborted, split, all_done;
    int finished[2]; long long done[2], total[2]; long speed[2];
    int fd[2];
    int dur;
} dl;

static void handle_event(J *ev);
/* reads what the helper said; returns 1 if anything came */
static int helper_poll(void) {
    if (hout < 0) return 0;
    int any = 0;
    for (;;) {
        ssize_t r = read(hout, hbuf + hlen, sizeof hbuf - 1 - hlen);
        if (r > 0) { hlen += (size_t)r; any = 1; continue; }
        if (r == 0) { /* helper ended */
            close(hout); hout = -1;
            if (!fatal_msg[0]) snprintf(fatal_msg, sizeof fatal_msg, "The YouTube helper stopped. Open the app again.");
            break;
        }
        break;
    }
    hbuf[hlen] = 0;
    char *start = hbuf, *nl;
    while ((nl = strchr(start, '\n'))) {
        *nl = 0;
        jp = start; J *ev = jval();
        handle_event(ev); jfree(ev);
        start = nl + 1;
    }
    hlen = strlen(start); memmove(hbuf, start, hlen + 1);
    if (hlen > sizeof hbuf - 4096) hlen = 0;
    return any;
}

static Row *row_by_tag(const char *tag) { int i = atoi(tag); return i >= 0 && i < nrows ? &rows[i] : NULL; }

static void handle_event(J *ev) {
    const char *e = jgs(ev, "ev");
    if (!strcmp(e, "hello")) { helper_ok = 1; snprintf(ytdlp_version, sizeof ytdlp_version, "%s", jgs(ev, "version")); }
    else if (!strcmp(e, "fatal")) {
        const char *m = jgs(ev, "msg");
        if (!strcmp(m, "nopython")) snprintf(fatal_msg, sizeof fatal_msg, "This app needs Python 3 on the Flipper. In the Terminal: sudo apt install python3");
        else snprintf(fatal_msg, sizeof fatal_msg, "%s", m);
    } else if (!strcmp(e, "results")) {
        Row *r = row_by_tag(jgs(ev, "tag"));
        if (!r) return;
        r->n = 0;
        J *items = jget(ev, "items");
        for (J *it = items ? items->k : NULL; it && r->n < MAXI; it = it->next) {
            Item *x = &r->items[r->n++]; memset(x, 0, sizeof *x);
            snprintf(x->id, sizeof x->id, "%s", jgs(it->v, "id"));
            snprintf(x->title, sizeof x->title, "%s", jgs(it->v, "title"));
            snprintf(x->channel, sizeof x->channel, "%s", jgs(it->v, "channel"));
            x->dur = (int)jgn(it->v, "dur"); x->views = (long long)jgn(it->v, "views");
            char tp[1200]; thumb_path(tp, sizeof tp, x->id);
            if (access(tp, R_OK) == 0 && decode_jpeg_gray(tp, &x->thumb[0][0], TW, TH) == 0) x->has_thumb = 1;
        }
        r->state = 2;
        if (r->n == 0) snprintf(r->msg, sizeof r->msg, "No videos found.");
        if (r->sel >= r->n) r->sel = 0;
    } else if (!strcmp(e, "thumb")) {
        const char *id = jgs(ev, "id");
        for (int i = 0; i < nrows; i++)
            for (int k = 0; k < rows[i].n; k++)
                if (!rows[i].items[k].has_thumb && !strcmp(rows[i].items[k].id, id) &&
                    decode_jpeg_gray(jgs(ev, "path"), &rows[i].items[k].thumb[0][0], TW, TH) == 0) rows[i].items[k].has_thumb = 1;
    } else if (!strcmp(e, "error")) {
        if (!strcmp(jgs(ev, "tag"), "get")) {
            if (strcmp(jgs(ev, "id"), dl.id)) return;
            if (dl.all_done) return;
            dl.failed = 1;
            snprintf(dl.msg, sizeof dl.msg, "%s", jgs(ev, "msg"));
        } else {
            Row *r = row_by_tag(jgs(ev, "tag"));
            if (r) { r->state = 3; snprintf(r->msg, sizeof r->msg, "%s", jgs(ev, "msg")); }
        }
    } else if (!strcmp(jgs(ev, "id"), dl.id)) {
        if (!strcmp(e, "stage")) snprintf(dl.msg, sizeof dl.msg, "%s", jgs(ev, "msg"));
        else if (!strcmp(e, "info")) {
            snprintf(dl.format, sizeof dl.format, "%s", jgs(ev, "format"));
            dl.dur = (int)jgn(ev, "dur");
            dl.split = !strcmp(jgs(ev, "mode"), "split");
            dl.total[0] = (long long)jgn(ev, "vsize"); dl.total[1] = (long long)jgn(ev, "asize");
            dl.done[0] = dl.done[1] = 0; dl.finished[0] = dl.finished[1] = 0;
            snprintf(dl.msg, sizeof dl.msg, "Loading the video");
        } else if (!strcmp(e, "progress")) {
            int k = !strcmp(jgs(ev, "part"), "a");
            dl.done[k] = (long long)jgn(ev, "done");
            if (jgn(ev, "total") > 0) dl.total[k] = (long long)jgn(ev, "total");
            dl.speed[k] = (long)jgn(ev, "speed");
        } else if (!strcmp(e, "finished")) { dl.finished[!strcmp(jgs(ev, "part"), "a")] = 1; }
        else if (!strcmp(e, "done")) { dl.all_done = 1; dl.finished[0] = dl.finished[1] = 1; }
    }
}

static void row_request(int i) {
    Row *r = &rows[i];
    if (r->state == 1 || r->state == 2 || !helper_ok) return;
    char q[256]; jquote(q, sizeof q, r->query);
    helper_send("{\"op\":\"search\",\"tag\":\"%d\",\"q\":%s,\"n\":%d}", i, q, MAXI);
    r->state = 1; r->msg[0] = 0;
}

/* ---- text helpers ---------------------------------------------------------------------- */
static int u8len(const char *s) { int n = 0, ch, i = 0; while (s[i]) { i = ui_next_char((const unsigned char *)s, i, &ch); n++; } return n; }
/* byte offset of the n-th character */
static int u8off(const char *s, int n) { int i = 0, ch; while (s[i] && n-- > 0) i = ui_next_char((const unsigned char *)s, i, &ch); return i; }
static void text_cut(int x, int y, const char *t, uint8_t c, int w) {
    int max = w / 6;
    if (u8len(t) <= max) { ui_text(x, y, t, c, w); return; }
    char b[256]; int o = u8off(t, max - 2); if (o > 250) o = 250;
    memcpy(b, t, o); strcpy(b + o, ".."); ui_text(x, y, b, c, w);
}
/* up to `lines` lines, word wrapped, the last one cut with ".." */
static void text_wrap(int x, int y, int w, const char *t, uint8_t c, int lines) {
    int cols = w / 6;
    for (int l = 0; l < lines && *t; l++) {
        while (*t == ' ') t++;
        int n = u8len(t);
        if (l == lines - 1 || n <= cols) { text_cut(x, y + l * 11, t, c, w); return; }
        int brk = cols, sp = -1;
        for (int k = 0; k < cols; k++) if (t[u8off(t, k)] == ' ') sp = k;
        if (sp > cols / 3) brk = sp;
        char b[256]; int o = u8off(t, brk); if (o > 250) o = 250;
        memcpy(b, t, o); b[o] = 0;
        ui_text(x, y + l * 11, b, c, w);
        t += o;
    }
}
static void fmt_dur(char *o, size_t n, int s) {
    if (s <= 0) { snprintf(o, n, "%s", ""); return; }
    if (s >= 3600) snprintf(o, n, "%d:%02d:%02d", s / 3600, s / 60 % 60, s % 60);
    else snprintf(o, n, "%d:%02d", s / 60, s % 60);
}
static void fmt_views(char *o, size_t n, long long v) {
    if (v <= 0) { o[0] = 0; return; }
    if (v >= 1000000000LL) snprintf(o, n, "%.1fB views", v / 1e9);
    else if (v >= 1000000) snprintf(o, n, "%.1fM views", v / 1e6);
    else if (v >= 1000) snprintf(o, n, "%lldK views", v / 1000);
    else snprintf(o, n, "%lld views", v);
}
static void bold(int x, int y, const char *t, uint8_t c, int w) { ui_text(x, y, t, c, w); ui_text(x + 1, y, t, c, w ? w - 1 : 0); }

/* the YouTube mark: rounded "screen" with a play triangle */
static void yt_logo(int x, int y, uint8_t fg, uint8_t bg) {
    ui_rrect(x, y, 15, 11, 3, fg, 1);
    for (int i = 0; i < 4; i++) ui_fill(x + 6 + i, y + 3 + i / 2, 1, 5 - (i / 2) * 2, bg);
    bold(x + 19, y + 1, "YouTube", fg, 0);
}
static const char *spin(void) { static const char *s[] = { ".  ", ".. ", "...", " ..", "  .", "   " }; return s[(pSDL_GetTicks() / 180) % 6]; }

/* ---- home screen ----------------------------------------------------------------------- */
#define BG 16
#define FG 255
#define DIM 150

static void draw_card(int x, int y, Item *it, int focused) {
    if (focused) ui_rrect(x - 3, y - 3, TW + 6, TH + 6, 3, FG, 1);
    if (it->has_thumb) blit_gray(x, y, TW, TH, &it->thumb[0][0]);
    else { ui_fill(x, y, TW, TH, 60); ui_text(x + TW / 2 - 9, y + TH / 2 - 5, "...", 160, 0); }
    char d[16]; fmt_dur(d, sizeof d, it->dur);
    if (d[0]) { int w = ui_text_w(d) + 3; ui_fill(x + TW - w - 1, y + TH - 11, w, 10, 0); ui_text(x + TW - w + 1, y + TH - 11, d, 255, 0); }
}

static void draw_row_cards(Row *r, int y, int focused_row) {
    if (r->state == 0 || r->state == 1) {
        for (int k = 0; k < 4; k++) ui_fill(4 + k * (TW + 8), y, TW, TH, 40);
        if (focused_row || r->state == 1) { char t[40]; snprintf(t, sizeof t, "Loading%s", spin()); ui_text(8, y + TH / 2 - 5, t, 200, 0); }
        return;
    }
    if (r->state == 3 || r->n == 0) {
        ui_rrect(4, y, UI_W - 8, TH, 3, 70, 0);
        text_wrap(10, y + 4, UI_W - 20, r->msg[0] ? r->msg : "Nothing here.", 200, 2);
        if (focused_row) ui_text(10, y + TH - 12, "Ok: try again", FG, 0);
        return;
    }
    for (int k = 0; k < r->n; k++) {
        int x = 4 + k * (TW + 8) - (int)lroundf(r->x);
        if (x > UI_W || x + TW < 0) continue;
        draw_card(x, y, &r->items[k], focused_row && k == r->sel);
    }
}

static void draw_home(void) {
    ui_clear(BG);
    int off = (int)lroundf(yanim * 18);
    /* top bar */
    ui_fill(0, 0, UI_W, 14, 0);
    yt_logo(3, 1, FG, 0);
    const char *s = "Search";
    int sw = ui_text_w(s) + 22, sx = UI_W - sw - 3;
    if (cur == -1) ui_rrect(sx, 1, sw, 12, 3, FG, 1);
    else ui_rrect(sx, 1, sw, 12, 3, 120, 0);
    /* a little magnifier */
    uint8_t mc = cur == -1 ? 0 : 200;
    ui_circle(sx + 8, 6, 3, mc, 0); ui_line(sx + 10, 9, sx + 12, 11, mc);
    ui_text(sx + 17, 2, s, mc, 0);

    if (fatal_msg[0]) { text_wrap(6, 30, UI_W - 12, fatal_msg, FG, 6); return; }
    if (!helper_ok) {
        char t[64]; snprintf(t, sizeof t, "Starting YouTube%s", spin());
        ui_text(UI_W / 2 - ui_text_w(t) / 2, 60, t, FG, 0);
        ui_text(UI_W / 2 - 63, 76, "(the first time ~30 s)", DIM, 0);
        return;
    }
    int ri = cur < 0 ? 0 : cur;
    Row *r = &rows[ri];
    int y0 = 17 + off;
    bold(5, y0, r->name, cur >= 0 ? FG : DIM, 0);
    if (r->state == 2 && r->n) { char c[16]; snprintf(c, sizeof c, "%d/%d", r->sel + 1, r->n); ui_text(UI_W - 4 - ui_text_w(c), y0, c, DIM, 0); }
    draw_row_cards(r, y0 + 13, cur >= 0);
    int ty = y0 + 13 + TH + 5;
    if (r->state == 2 && r->n) {
        Item *it = &r->items[r->sel];
        text_wrap(5, ty, UI_W - 10, it->title, cur >= 0 ? FG : DIM, 2);
        char v[32], line[160]; fmt_views(v, sizeof v, it->views);
        snprintf(line, sizeof line, "%s%s%s", it->channel, it->channel[0] && v[0] ? " - " : "", v);
        text_cut(5, ty + 23, line, DIM, UI_W - 10);
    }
    /* the next row peeks in at the bottom */
    if (ri + 1 < nrows) {
        Row *n = &rows[ri + 1];
        int ny = ty + 37;
        ui_text(5, ny, n->name, DIM, 0);
        for (int k = 0; k < 6; k++) {
            int x = 4 + k * 44, y = ny + 12;
            if (n->state == 2 && k < n->n && n->items[k].has_thumb) {
                /* every second pixel: a small copy */
                for (int r2 = 0; r2 < TH / 2 && y + r2 < UI_H; r2++)
                    for (int c2 = 0; c2 < TW / 2; c2++) {
                        uint8_t g = n->items[k].thumb[r2 * 2][c2 * 2] * 2 / 3;
                        if (x + c2 < UI_W) ui.fb[y + r2][x + c2][0] = ui.fb[y + r2][x + c2][1] = ui.fb[y + r2][x + c2][2] = g;
                    }
            } else ui_fill(x, y, TW / 2, TH / 2, 34);
        }
    }
}

/* ---- search ---------------------------------------------------------------------------- */
static const char *KB[5] = { "1234567890", "qwertyuiop", "asdfghjkl'", "zxcvbnm-.?", "" };
static int search_screen(char *q, size_t qcap) {
    int kr = 1, kc = 0, physical = 0;
    ui.text_mode = 1;
    for (;;) {
        int k;
        while ((k = ui_key()) != K_NONE) {
            size_t n = strlen(q);
            if (k == K_QUIT || k == K_CLOSE) { ui_close(); exit(0); }
            if (k == K_CHAR) { if (n + 1 < qcap && n < 60) { q[n] = (char)ui.ch; q[n + 1] = 0; } physical = 1; continue; }
            if (k == K_BACK) { if (n) q[n - 1] = 0; else { ui.text_mode = 0; return 0; } continue; }
            if (k == K_UP && kr > 0) kr--;
            if (k == K_DOWN && kr < 4) kr++;
            if (kr == 4) { if (kc > 2) kc = 2; }
            if (k == K_LEFT) kc = kc > 0 ? kc - 1 : (kr == 4 ? 2 : 9);
            if (k == K_RIGHT) kc = kc < (kr == 4 ? 2 : 9) ? kc + 1 : 0;
            if (k == K_OK) {
                if (physical && n) { ui.text_mode = 0; return 1; }
                if (kr < 4) { if (n + 1 < qcap && n < 60) { q[n] = KB[kr][kc]; q[n + 1] = 0; } }
                else if (kc == 0) { if (n + 1 < qcap && n < 60 && n) { q[n] = ' '; q[n + 1] = 0; } }
                else if (kc == 1) { if (n) q[n - 1] = 0; }
                else if (n) { ui.text_mode = 0; return 1; }
            }
            if (k != K_OK) physical = physical && k == K_CHAR;
        }
        ui_clear(BG);
        ui_fill(0, 0, UI_W, 14, 0);
        yt_logo(3, 1, FG, 0);
        ui_text(UI_W - 3 - ui_text_w("Search"), 2, "Search", DIM, 0);
        /* query box */
        ui_rrect(4, 17, UI_W - 8, 15, 4, FG, 1);
        ui_circle(12, 24, 3, 0, 0); ui_line(14, 27, 16, 29, 0);
        int maxc = (UI_W - 34) / 6, len = u8len(q);
        const char *shown = len > maxc ? q + u8off(q, len - maxc) : q;
        int tw = ui_text(21, 20, shown, 0, UI_W - 34);
        if ((pSDL_GetTicks() / 450) % 2 == 0) ui_fill(22 + tw, 19, 1, 11, 0);
        if (!q[0]) ui_text(24, 20, "Type to search YouTube", 140, 0);
        /* keyboard */
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 10; c++) {
                int x = 5 + c * 25, y = 36 + r * 17, on = kr == r && kc == c;
                ui_rrect(x, y, 22, 15, 3, on ? FG : 55, 1);
                char t[2] = { KB[r][c], 0 };
                ui_text(x + 8, y + 3, t, on ? 0 : FG, 0);
            }
        const char *sp[3] = { "Space", "Delete", "Search" };
        int wx[3] = { 5, 105, 180 }, ww[3] = { 97, 72, 71 };
        for (int c = 0; c < 3; c++) {
            int on = kr == 4 && kc == c, y = 36 + 4 * 17;
            ui_rrect(wx[c], y, ww[c], 15, 3, on ? FG : (c == 2 ? 90 : 55), 1);
            ui_text(wx[c] + ww[c] / 2 - ui_text_w(sp[c]) / 2, y + 3, sp[c], on ? 0 : FG, 0);
        }
        ui_fill(0, UI_H - 11, UI_W, 11, 0);
        ui_text(3, UI_H - 10, "Ok: key  Back: delete  PC keys: type", DIM, UI_W - 6);
        ui_present();
        pSDL_Delay(30);
    }
}

/* ---- playing --------------------------------------------------------------------------- */
static void draw_loading(Item *it, int pct) {
    ui_clear(BG);
    ui_fill(0, 0, UI_W, 14, 0);
    yt_logo(3, 1, FG, 0);
    static uint8_t big[BIGH][BIGW]; static char big_id[12];
    char tp[1200]; thumb_path(tp, sizeof tp, it->id);
    if (strcmp(big_id, it->id)) { memset(big, 50, sizeof big); if (decode_jpeg_gray(tp, &big[0][0], BIGW, BIGH) == 0) snprintf(big_id, sizeof big_id, "%s", it->id); }
    blit_gray(6, 19, BIGW, BIGH, &big[0][0]);
    int x = 124, w = UI_W - x - 4;
    text_wrap(x, 19, w, it->title, FG, 4);
    text_cut(x, 66, it->channel, DIM, w);
    int y = 88;
    if (dl.failed) {
        ui_text(6, y, "This video cannot be played:", FG, 0);
        text_wrap(6, y + 12, UI_W - 12, dl.msg, 200, 3);
    } else {
        char line[200];
        if (pct >= 0) snprintf(line, sizeof line, "%s %d %%", dl.msg[0] ? dl.msg : "Loading", pct);
        else snprintf(line, sizeof line, "%s%s", dl.msg[0] ? dl.msg : "Asking YouTube", spin());
        text_cut(6, y, line, FG, UI_W - 12);
        ui_rrect(6, y + 14, UI_W - 12, 7, 3, 90, 0);
        int bw = pct > 0 ? (UI_W - 16) * pct / 100 : 0;
        if (pct < 0) { int t = (pSDL_GetTicks() / 8) % (UI_W - 40); ui_fill(8 + t, y + 16, 22, 3, FG); }
        else ui_fill(8, y + 16, bw, 3, FG);
        long sp = dl.speed[0] + dl.speed[1];
        if (sp > 0) {
            char s[48];
            if (sp >= 1048576) snprintf(s, sizeof s, "%.1f MB/s", sp / 1048576.0);
            else snprintf(s, sizeof s, "%ld KB/s", sp / 1024);
            ui_text(6, y + 25, s, DIM, 0);
        }
    }
    ui_fill(0, UI_H - 11, UI_W, 11, 0);
    ui_text(3, UI_H - 10, dl.failed ? "Back: to the videos" : "Back: cancel", DIM, 0);
}
static int dl_pct(void) {
    long long t = dl.total[0] + dl.total[1], d = dl.done[0] + dl.done[1];
    if (dl.all_done) return 100;
    if (t > 0) { long long p = d * 100 / t; return p > 100 ? 100 : (int)p; }
    return -1;
}

/* the player reads the file while it is still loading: wait for more when it gets there */
static Item *dl_item;
static int part_done(int k) { return dl.finished[k] || dl.all_done; }
static int wait_for(int k, off_t want_end, int for_seek) {
    unsigned last_draw = 0;
    for (;;) {
        struct stat st;
        if (fstat(dl.fd[k], &st) == 0 && (st.st_size >= want_end || part_done(k))) return 0;
        if (dl.failed || dl.aborted) return -1;
        helper_poll();
        int key = ui_key();
        if (key == K_BACK || key == K_QUIT || key == K_CLOSE) { dl.aborted = key == K_BACK ? 1 : 2; return -1; }
        unsigned t = pSDL_GetTicks();
        if (t - last_draw > 100) {
            last_draw = t;
            int p = dl_pct();
            if (!mp4_opened && dl_item) { draw_loading(dl_item, p < 0 ? 0 : p); ui_present(); pSDL_Delay(30); continue; }
            /* keep the picture, a band on top says it is loading */
            ui_fill(0, 0, UI_W, 13, 0);
            char m[96];
            if (p >= 0) snprintf(m, sizeof m, "%s %d %%%s", for_seek ? "Loading further" : "Buffering", p, spin());
            else snprintf(m, sizeof m, "%s%s", for_seek ? "Loading further" : "Buffering", spin());
            ui_text(3, 2, m, 255, UI_W - 6);
            ui_present();
        }
        pSDL_Delay(30);
    }
}
static int io_read(void *op, uint8_t *buf, int size) {
    int k = (int)(intptr_t)op;
    for (;;) {
        ssize_t r = read(dl.fd[k], buf, (size_t)size);
        if (r > 0) return (int)r;
        if (r < 0 && errno != EINTR) return AVERROR(errno);
        if (part_done(k)) {
            r = read(dl.fd[k], buf, (size_t)size);  /* the last bytes may have come after the check */
            return r > 0 ? (int)r : AVERROR_EOF;
        }
        off_t pos = lseek(dl.fd[k], 0, SEEK_CUR);
        if (wait_for(k, pos + 1, 0) != 0) return dl.aborted ? AVERROR_EXIT : AVERROR_EOF;
    }
}
static int64_t io_seek(void *op, int64_t off, int whence) {
    int k = (int)(intptr_t)op;
    struct stat st;
    if (whence & AVSEEK_SIZE) {
        if (part_done(k) && fstat(dl.fd[k], &st) == 0) return st.st_size;
        return dl.total[k] > 0 ? dl.total[k] : -1;
    }
    whence &= ~AVSEEK_FORCE;
    if (whence == SEEK_END) {
        if (!part_done(k) && wait_for(k, (off_t)1 << 60, 1) != 0) return -1;
        return lseek(dl.fd[k], (off_t)off, SEEK_END);
    }
    off_t cur = lseek(dl.fd[k], 0, SEEK_CUR);
    off_t to = whence == SEEK_CUR ? cur + (off_t)off : (off_t)off;
    if (to < 0) return -1;
    if (wait_for(k, to, 1) != 0 && !(fstat(dl.fd[k], &st) == 0 && st.st_size >= to)) return -1;
    return lseek(dl.fd[k], to, SEEK_SET);
}

static void cleanup_download(void) {
    if (dl.active && !dl.all_done && !dl.failed) helper_send("{\"op\":\"cancel\"}");
    for (int k = 0; k < 2; k++) {
        if (dl.fd[k] >= 0) close(dl.fd[k]);
        dl.fd[k] = -1;
        if (dl.path[k][0]) unlink(dl.path[k]);
    }
    dl.active = 0;
}

static long long fsize(const char *p) { struct stat st; return stat(p, &st) == 0 ? (long long)st.st_size : 0; }

static void play_item(Item *it) {
    /* a download from before may still be stopping */
    for (int i = 0; i < 40 && dl.active; i++) { helper_poll(); pSDL_Delay(25); }
    memset(&dl, 0, sizeof dl); dl.fd[0] = dl.fd[1] = -1;
    snprintf(dl.id, sizeof dl.id, "%s", it->id);
    snprintf(dl.path[0], sizeof dl.path[0], "%s/video-%s.v", cache_dir, it->id);
    snprintf(dl.path[1], sizeof dl.path[1], "%s/video-%s.a", cache_dir, it->id);
    unlink(dl.path[0]); unlink(dl.path[1]);
    char p0[1200], p1[1200]; jquote(p0, sizeof p0, dl.path[0]); jquote(p1, sizeof p1, dl.path[1]);
    helper_send("{\"op\":\"get\",\"id\":\"%s\",\"out\":%s,\"aout\":%s}", it->id, p0, p1);
    dl.active = 1;
    ui_log("load %s: %s", it->id, it->title);
    /* wait until there is enough to start */
    for (;;) {
        helper_poll();
        int k;
        while ((k = ui_key()) != K_NONE) {
            if (k == K_QUIT || k == K_CLOSE) { cleanup_download(); ui_close(); exit(0); }
            if (k == K_BACK) { cleanup_download(); return; }
        }
        if (fatal_msg[0] && !dl.failed) { dl.failed = 1; snprintf(dl.msg, sizeof dl.msg, "%s", fatal_msg); }
        long long hv = fsize(dl.path[0]), ha = fsize(dl.path[1]);
        int pct = dl_pct(), ready;
        if (dl.split) ready = (part_done(0) || hv >= 256 * 1024 || (dl.total[0] && hv >= dl.total[0])) &&
                              (part_done(1) || ha >= 128 * 1024 || (dl.total[1] && ha >= dl.total[1]));
        else ready = part_done(0) || hv >= 2 * 1024 * 1024 || (hv > 0 && pct >= 30);
        if (!dl.failed && dl.format[0] && ready) break;
        if (!dl.failed && dl.all_done) break;
        draw_loading(it, hv + ha > 0 ? (pct < 0 ? 0 : pct) : -1);
        ui_present();
        pSDL_Delay(30);
    }
    dl.fd[0] = open(dl.path[0], O_RDONLY);
    if (dl.split) dl.fd[1] = open(dl.path[1], O_RDONLY);
    if (dl.fd[0] < 0 || (dl.split && dl.fd[1] < 0)) { cleanup_download(); return; }
    AVIOContext *io0 = avio_alloc_context(av_malloc(65536), 65536, 0, (void *)(intptr_t)0, io_read, NULL, io_seek);
    AVIOContext *io1 = dl.split ? avio_alloc_context(av_malloc(65536), 65536, 0, (void *)(intptr_t)1, io_read, NULL, io_seek) : NULL;
    mp4_custom_io = io0; mp4_custom_io2 = io1; mp4_audio_path = dl.split ? dl.path[1] : NULL;
    mp4_opened = 0; dl_item = it;
    mp4_title = "YouTube";
    ui_log("play %s (%s)", it->id, dl.format);
    play(dl.path[0], it->title);
    mp4_custom_io = mp4_custom_io2 = NULL; mp4_audio_path = NULL;
    if (io0) { av_freep(&io0->buffer); avio_context_free(&io0); }
    if (io1) { av_freep(&io1->buffer); avio_context_free(&io1); }
    int quit = dl.aborted == 2;
    cleanup_download();
    if (quit) { ui_close(); exit(0); }
}

/* ---- main ------------------------------------------------------------------------------ */
static void ensure_cache(void) {
    const char *xdg = getenv("XDG_CACHE_HOME"), *home = getenv("HOME");
    if (getenv("YT_CACHE")) snprintf(cache_dir, sizeof cache_dir, "%s", getenv("YT_CACHE"));
    else if (xdg && *xdg) snprintf(cache_dir, sizeof cache_dir, "%s/flipper-youtube", xdg);
    else snprintf(cache_dir, sizeof cache_dir, "%s/.cache/flipper-youtube", home && *home ? home : "/tmp");
    char t[1100];
    snprintf(t, sizeof t, "%s", cache_dir);
    for (char *s = t + 1; *s; s++) if (*s == '/') { *s = 0; mkdir(t, 0755); *s = '/'; }
    mkdir(t, 0755);
    snprintf(t, sizeof t, "%s/thumbs", cache_dir); mkdir(t, 0755);
    setenv("YT_CACHE", cache_dir, 1);
    /* pictures of old searches: keep the folder small */
    snprintf(t, sizeof t, "%s/thumbs", cache_dir);
    DIR *td = opendir(t); int nth = 0;
    if (td) { struct dirent *e; while ((e = readdir(td))) nth += e->d_name[0] != '.'; closedir(td); }
    if (nth > 800 && (td = opendir(t))) {
        struct dirent *e; char f[1300];
        while ((e = readdir(td))) if (e->d_name[0] != '.') { snprintf(f, sizeof f, "%s/%s", t, e->d_name); unlink(f); }
        closedir(td);
    }
    /* old videos from a crash */
    DIR *d = opendir(cache_dir);
    if (d) { struct dirent *e; while ((e = readdir(d))) if (!strncmp(e->d_name, "video-", 6)) { snprintf(t, sizeof t, "%s/%s", cache_dir, e->d_name); unlink(t); } closedir(d); }
}

int main(void) {
    av_log_set_level(AV_LOG_ERROR);
    ensure_cache();
    if (ui_open("YouTube") != 0) return 1;
    sound_open();
    ui_log("youtube %s started, %s", VERSION, snd_state);
    if (helper_start() != 0) snprintf(fatal_msg, sizeof fatal_msg, "Could not start the YouTube helper.");
    for (size_t i = 0; i < sizeof HOME_ROWS / sizeof HOME_ROWS[0] && nrows < MAXR - 1; i++) {
        Row *r = &rows[nrows++];
        snprintf(r->name, sizeof r->name, "%s", HOME_ROWS[i].name);
        snprintf(r->query, sizeof r->query, "%s", HOME_ROWS[i].q);
    }
    cur = 0;
    char query[128] = "";
    for (;;) {
        helper_poll();
        if (helper_ok) {
            int ri = cur < 0 ? 0 : cur;
            for (int i = ri; i < nrows && i <= ri + 1; i++) row_request(i);
        }
        int k;
        while ((k = ui_key()) != K_NONE) {
            if (k == K_QUIT || k == K_CLOSE) goto out;
            if (k == K_BACK) { if (cur > 0) { cur = 0; yanim = 1; } else goto out; continue; }
            if (k == K_Z) { cur = -1; k = K_OK; }
            if (cur == -1) {
                if (k == K_DOWN) { cur = 0; yanim = 0.6f; }
                if (k == K_OK && helper_ok) {
                    if (search_screen(query, sizeof query) && query[0]) {
                        /* results go in as the first row */
                        int at = (nrows > 0 && !strncmp(rows[0].name, "Results", 7)) ? 0 : -1;
                        if (at < 0) {
                            if (nrows == MAXR) nrows--;
                            memmove(&rows[1], &rows[0], sizeof(Row) * (size_t)nrows); nrows++; at = 0;
                        }
                        Row *r = &rows[0]; memset(r, 0, sizeof *r);
                        snprintf(r->name, sizeof r->name, "Results: %.36s", query);
                        snprintf(r->query, sizeof r->query, "%s", query);
                        cur = 0; yanim = 0.6f;
                    }
                }
                continue;
            }
            Row *r = &rows[cur];
            if (k == K_UP) { if (cur > 0) { cur--; yanim = -1; } else cur = -1; }
            if (k == K_DOWN && cur < nrows - 1) { cur++; yanim = 1; }
            if (k == K_LEFT && r->sel > 0) r->sel--;
            if (k == K_RIGHT && r->sel < r->n - 1) r->sel++;
            if (k == K_OK) {
                if (r->state == 3) { r->state = 0; row_request(cur); }
                else if (r->state == 2 && r->n) play_item(&r->items[r->sel]);
            }
        }
        /* easing */
        for (int i = 0; i < nrows; i++) {
            Row *r = &rows[i];
            float want = r->sel * (TW + 8) - (UI_W - TW) / 2.0f + 4;
            float maxx = r->n * (TW + 8) - UI_W + 4; if (maxx < 0) maxx = 0;
            if (want < 0) want = 0;
            if (want > maxx) want = maxx;
            r->x_to = want;
            r->x += (r->x_to - r->x) * 0.35f;
            if (fabsf(r->x_to - r->x) < 0.5f) r->x = r->x_to;
        }
        yanim *= 0.6f; if (fabsf(yanim) < 0.03f) yanim = 0;
        draw_home();
        ui_present();
        pSDL_Delay(25);
    }
out:
    helper_send("{\"op\":\"quit\"}");
    if (hpid > 0) { usleep(100000); kill(hpid, SIGTERM); waitpid(hpid, NULL, WNOHANG); }
    ui_close();
    return 0;
}
