/* Bluetooth for the Flipper One in the Flipper Emulator.
 *
 * Finds, pairs, connects and forgets Bluetooth devices with the Bluetooth adapter the
 * Flipper Emulator hands over from the PC (File Manager > Hardware > Bluetooth).
 * It drives BlueZ of Flipper OS through its own command line tool, bluetoothctl, so it
 * needs no library of its own. Headphones and speakers then play the Flipper's sound
 * (PipeWire picks them up), keyboards and mice work on the Flipper.
 *
 * Keys: Up/Down choose, Ok opens a device or starts a scan, Back goes back / closes.
 *
 * SPDX-License-Identifier: MIT
 */
#include <ctype.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <sys/wait.h>
#include <time.h>
#include "icons.h"

#define VERSION "1.1"
#define MAXDEV 64

typedef struct {
    char mac[18];
    char name[64];
    char icon[32];
    int paired, connected, trusted, rssi, have_rssi;
} Dev;

static Dev devs[MAXDEV];
static int ndev;
static char adapter_msg[200];
static int adapter_ok;
static int powered;

/* ---- running bluetoothctl -------------------------------------------------------------- */
static const char *btctl(void) {
    static char path[64];
    if (path[0]) return path;
    const char *c[] = { "/usr/bin/bluetoothctl", "/bin/bluetoothctl", "/usr/local/bin/bluetoothctl", NULL };
    const char *env = getenv("BTCTL");   /* tests */
    if (env) { snprintf(path, sizeof path, "%s", env); return path; }
    for (int i = 0; c[i]; i++) if (access(c[i], X_OK) == 0) { snprintf(path, sizeof path, "%s", c[i]); return path; }
    return NULL;
}

/* strips the colour codes bluetoothctl writes even into a pipe */
static void strip_ansi(char *s) {
    char *o = s;
    for (char *p = s; *p; p++) {
        if (*p == 0x1b) {
            p++;
            if (*p == '[') { while (*p && !isalpha((unsigned char)*p)) p++; }
            if (!*p) break;
            continue;
        }
        if (*p == '\001' || *p == '\002' || *p == '\r') continue;
        *o++ = *p;
    }
    *o = 0;
}

/* runs bluetoothctl with arguments, waits at most timeout_s, returns its output */
static int run_btctl(char *out, size_t outsz, int timeout_s, const char *a1, const char *a2, const char *a3, const char *a4) {
    const char *exe = btctl();
    if (out && outsz) out[0] = 0;
    if (!exe) return -1;
    int fd[2];
    if (pipe(fd) != 0) return -1;
    pid_t pid = fork();
    if (pid < 0) { close(fd[0]); close(fd[1]); return -1; }
    if (pid == 0) {
        dup2(fd[1], 1); dup2(fd[1], 2); close(fd[0]); close(fd[1]);
        int nul = open("/dev/null", O_RDONLY); if (nul >= 0) { dup2(nul, 0); close(nul); }
        const char *argv[8]; int n = 0;
        argv[n++] = exe;
        if (a1) argv[n++] = a1;
        if (a2) argv[n++] = a2;
        if (a3) argv[n++] = a3;
        if (a4) argv[n++] = a4;
        argv[n] = NULL;
        execv(exe, (char *const *)argv);
        _exit(127);
    }
    close(fd[1]);
    fcntl(fd[0], F_SETFL, O_NONBLOCK);
    size_t len = 0;
    time_t end = time(NULL) + timeout_s;
    int status = -1, done = 0;
    while (!done) {
        char buf[1024];
        ssize_t r = read(fd[0], buf, sizeof buf);
        if (r > 0) {
            if (out && len + 1 < outsz) {
                size_t take = (size_t)r < outsz - 1 - len ? (size_t)r : outsz - 1 - len;
                memcpy(out + len, buf, take); len += take; out[len] = 0;
            }
            continue;
        }
        if (r == 0) {
            waitpid(pid, &status, 0); done = 1; break;
        }
        if (waitpid(pid, &status, WNOHANG) == pid) { done = 1; break; }
        if (time(NULL) > end) { kill(pid, SIGTERM); usleep(200000); kill(pid, SIGKILL); waitpid(pid, &status, 0); status = -2; break; }
        usleep(50000);
    }
    close(fd[0]);
    if (out) strip_ansi(out);
    if (status == -2) return -2;
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

/* ---- device list ----------------------------------------------------------------------- */
static int valid_mac(const char *m) {
    if (strlen(m) != 17) return 0;
    for (int i = 0; i < 17; i++) {
        if (i % 3 == 2) { if (m[i] != ':') return 0; }
        else if (!isxdigit((unsigned char)m[i])) return 0;
    }
    return 1;
}

static void parse_info(Dev *d, const char *txt) {
    const char *line = txt;
    while (line && *line) {
        const char *nl = strchr(line, '\n');
        char l[256]; size_t n = nl ? (size_t)(nl - line) : strlen(line);
        if (n >= sizeof l) n = sizeof l - 1;
        memcpy(l, line, n); l[n] = 0;
        char *p = l; while (*p == ' ' || *p == '\t') p++;
        if (!strncmp(p, "Name: ", 6)) snprintf(d->name, sizeof d->name, "%s", p + 6);
        else if (!strncmp(p, "Alias: ", 7) && !d->name[0]) snprintf(d->name, sizeof d->name, "%s", p + 7);
        else if (!strncmp(p, "Icon: ", 6)) snprintf(d->icon, sizeof d->icon, "%s", p + 6);
        else if (!strncmp(p, "Paired: ", 8)) d->paired = !strncmp(p + 8, "yes", 3);
        else if (!strncmp(p, "Connected: ", 11)) d->connected = !strncmp(p + 11, "yes", 3);
        else if (!strncmp(p, "Trusted: ", 9)) d->trusted = !strncmp(p + 9, "yes", 3);
        else if (!strncmp(p, "RSSI: ", 6)) {
            const char *q = strchr(p, '('); d->rssi = q ? atoi(q + 1) : atoi(p + 6); d->have_rssi = 1;
        }
        line = nl ? nl + 1 : NULL;
    }
}

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void refresh_devices(void) {
    static char out[65536], info[8192];
    Dev tmp[MAXDEV]; int n = 0;
    run_btctl(out, sizeof out, 8, "devices", NULL, NULL, NULL);
    char *save = NULL;
    for (char *l = strtok_r(out, "\n", &save); l && n < MAXDEV; l = strtok_r(NULL, "\n", &save)) {
        char *p = strstr(l, "Device ");
        if (!p) continue;
        p += 7;
        char mac[18]; snprintf(mac, sizeof mac, "%.17s", p);
        if (!valid_mac(mac)) continue;
        int dup = 0; for (int i = 0; i < n; i++) if (!strcmp(tmp[i].mac, mac)) dup = 1;
        if (dup) continue;
        Dev d; memset(&d, 0, sizeof d);
        snprintf(d.mac, sizeof d.mac, "%s", mac);
        const char *nm = p + 17; while (*nm == ' ') nm++;
        snprintf(d.name, sizeof d.name, "%s", nm);
        run_btctl(info, sizeof info, 5, "info", mac, NULL, NULL);
        char keep[64]; snprintf(keep, sizeof keep, "%s", d.name); d.name[0] = 0;
        parse_info(&d, info);
        if (!d.name[0]) snprintf(d.name, sizeof d.name, "%s", keep[0] ? keep : mac);
        tmp[n++] = d;
    }
    /* connected first, then paired, then by signal */
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            int si = tmp[i].connected * 4 + tmp[i].paired * 2, sj = tmp[j].connected * 4 + tmp[j].paired * 2;
            int sw = sj > si || (sj == si && tmp[j].have_rssi && (!tmp[i].have_rssi || tmp[j].rssi > tmp[i].rssi));
            if (sw) { Dev t = tmp[i]; tmp[i] = tmp[j]; tmp[j] = t; }
        }
    pthread_mutex_lock(&lock);
    memcpy(devs, tmp, sizeof(Dev) * n); ndev = n;
    pthread_mutex_unlock(&lock);
}

static void check_adapter(void) {
    static char out[8192];
    adapter_ok = 0; powered = 0;
    if (!btctl()) { snprintf(adapter_msg, sizeof adapter_msg, "bluetoothctl (BlueZ) is missing in this Flipper OS."); return; }
    int r = run_btctl(out, sizeof out, 6, "show", NULL, NULL, NULL);
    if (r != 0 || strstr(out, "No default controller") || !strstr(out, "Controller")) {
        snprintf(adapter_msg, sizeof adapter_msg,
                 "No Bluetooth adapter. Set it up on the PC: File Manager > Hardware > Bluetooth > Set up (Windows).");
        return;
    }
    adapter_ok = 1;
    powered = strstr(out, "Powered: yes") != NULL;
    if (!powered) {
        run_btctl(NULL, 0, 6, "power", "on", NULL, NULL);
        run_btctl(out, sizeof out, 6, "show", NULL, NULL, NULL);
        powered = strstr(out, "Powered: yes") != NULL;
    }
    adapter_msg[0] = 0;
    if (!powered) snprintf(adapter_msg, sizeof adapter_msg, "The adapter is off and could not be switched on.");
}

/* ---- background work ------------------------------------------------------------------- */
enum { JOB_NONE, JOB_REFRESH, JOB_SCAN, JOB_PAIR, JOB_CONNECT, JOB_DISCONNECT, JOB_FORGET };
static volatile int job, job_busy;
static char job_mac[18];
static char job_msg[200];
static volatile int scan_left;
static int pending_job; static char pending_mac[18];
static pthread_mutex_t jlock = PTHREAD_MUTEX_INITIALIZER;

static void *worker(void *arg) {
    (void)arg;
    static char out[16384];
    for (;;) {
        pthread_mutex_lock(&jlock);
        if (job == JOB_NONE && pending_job != JOB_NONE) {
            snprintf(job_mac, sizeof job_mac, "%s", pending_mac);
            job_msg[0] = 0;
            job = pending_job; pending_job = JOB_NONE;
        }
        pthread_mutex_unlock(&jlock);
        if (job == JOB_NONE) { usleep(50000); continue; }
        int j = job; char mac[18]; snprintf(mac, sizeof mac, "%s", job_mac);
        job_busy = 1;
        switch (j) {
        case JOB_REFRESH:
            check_adapter();
            if (adapter_ok) refresh_devices();
            break;
        case JOB_SCAN: {
            /* bluetoothctl keeps the discovery on for the given time; refresh meanwhile */
            pid_t pid = fork();
            if (pid == 0) {
                int nul = open("/dev/null", O_RDWR); if (nul >= 0) { dup2(nul, 0); dup2(nul, 1); dup2(nul, 2); }
                execl(btctl(), btctl(), "--timeout", "15", "scan", "on", (char *)NULL);
                _exit(127);
            }
            for (int s = 15; s > 0; s -= 3) {
                scan_left = s;
                sleep(3);
                refresh_devices();
            }
            scan_left = 0;
            if (pid > 0) { kill(pid, SIGTERM); waitpid(pid, NULL, 0); }
            refresh_devices();
            snprintf(job_msg, sizeof job_msg, "Scan finished: %d device%s.", ndev, ndev == 1 ? "" : "s");
            break;
        }
        case JOB_PAIR: {
            int r = run_btctl(out, sizeof out, 40, "--agent", "NoInputNoOutput", "pair", mac);
            int ok = r == 0 || strstr(out, "Pairing successful") || strstr(out, "AlreadyExists");
            if (ok) {
                run_btctl(NULL, 0, 8, "trust", mac, NULL, NULL);
                r = run_btctl(out, sizeof out, 25, "connect", mac, NULL, NULL);
                if (r == 0 || strstr(out, "Connection successful")) snprintf(job_msg, sizeof job_msg, "Paired and connected.");
                else snprintf(job_msg, sizeof job_msg, "Paired. Connecting failed - is the device on and near?");
            } else {
                const char *e = strstr(out, "Failed to pair: ");
                char why[120] = "";
                if (e) { snprintf(why, sizeof why, "%s", e + 16); char *nl = strchr(why, '\n'); if (nl) *nl = 0; }
                snprintf(job_msg, sizeof job_msg, "Pairing failed%s%s. Put the device into pairing mode and try again.", why[0] ? ": " : "", why);
            }
            refresh_devices();
            break;
        }
        case JOB_CONNECT: {
            int r = run_btctl(out, sizeof out, 25, "connect", mac, NULL, NULL);
            snprintf(job_msg, sizeof job_msg, "%s", (r == 0 || strstr(out, "Connection successful")) ? "Connected." : "Connecting failed - is the device on and near?");
            refresh_devices();
            break;
        }
        case JOB_DISCONNECT:
            run_btctl(out, sizeof out, 15, "disconnect", mac, NULL, NULL);
            snprintf(job_msg, sizeof job_msg, "Disconnected.");
            refresh_devices();
            break;
        case JOB_FORGET:
            run_btctl(out, sizeof out, 15, "remove", mac, NULL, NULL);
            snprintf(job_msg, sizeof job_msg, "Device forgotten.");
            refresh_devices();
            break;
        }
        job = JOB_NONE;
        job_busy = 0;
    }
    return NULL;
}

/* a job asked for while another runs waits for it (a refresh never replaces one) */
static void start_job(int j, const char *mac) {
    pthread_mutex_lock(&jlock);
    if (!(j == JOB_REFRESH && pending_job != JOB_NONE)) {
        pending_job = j;
        snprintf(pending_mac, sizeof pending_mac, "%s", mac ? mac : "");
    }
    pthread_mutex_unlock(&jlock);
}
static int working(void) { return job != JOB_NONE || job_busy || pending_job != JOB_NONE; }

/* what kind of device: BlueZ's icon name first, then the device's name */
static int dev_kind(const Dev *d) {
    const char *ic = d->icon;
    char n[64]; size_t i;
    for (i = 0; d->name[i] && i < sizeof n - 1; i++) n[i] = (char)tolower((unsigned char)d->name[i]);
    n[i] = 0;
    if (strstr(ic, "keyboard")) return IC_KEYBOARD;
    if (strstr(ic, "mouse") || strstr(ic, "tablet")) return IC_MOUSE;
    if (strstr(ic, "gaming") || strstr(ic, "joystick")) return IC_GAMEPAD;
    if (strstr(ic, "headset") || strstr(ic, "headphone")) return IC_HEADPHONES;
    if (strstr(ic, "video-display") || strstr(ic, "tv")) return IC_TV;
    if (strstr(ic, "audio") || strstr(ic, "speaker") || strstr(ic, "multimedia")) return IC_SPEAKER;
    if (strstr(ic, "phone")) return IC_PHONE;
    if (strstr(ic, "computer")) return IC_COMPUTER;
    if (strstr(ic, "printer")) return IC_PRINTER;
    if (strstr(ic, "camera")) return IC_CAMERA;
    if (strstr(ic, "watch")) return IC_WATCH;
    if (strstr(n, "keyboard") || strstr(n, "keys")) return IC_KEYBOARD;
    if (strstr(n, "mouse") || strstr(n, "mx ") || strstr(n, "trackpad")) return IC_MOUSE;
    if (strstr(n, "controller") || strstr(n, "gamepad") || strstr(n, "xbox") || strstr(n, "dualsense") || strstr(n, "dualshock") || strstr(n, "joy-con") || strstr(n, "pro controller")) return IC_GAMEPAD;
    if (strstr(n, "buds") || strstr(n, "airpods") || strstr(n, "headphone") || strstr(n, "headset") || strstr(n, "wh-") || strstr(n, "wf-") || strstr(n, "earbud") || strstr(n, "bose qc")) return IC_HEADPHONES;
    if (strstr(n, " tv") || strstr(n, "tv ") || strstr(n, "[tv]") || strstr(n, "bravia") || strstr(n, "fire tv") || strstr(n, "chromecast") || strstr(n, "monitor")) return IC_TV;
    if (strstr(n, "speaker") || strstr(n, "jbl") || strstr(n, "soundbar") || strstr(n, "boom") || strstr(n, "sonos") || strstr(n, "echo")) return IC_SPEAKER;
    if (strstr(n, "watch") || strstr(n, "band")) return IC_WATCH;
    if (strstr(n, "iphone") || strstr(n, "galaxy") || strstr(n, "pixel") || strstr(n, "phone")) return IC_PHONE;
    if (strstr(n, "macbook") || strstr(n, "laptop") || strstr(n, "-pc") || strstr(n, "desktop")) return IC_COMPUTER;
    return IC_BT;
}

static const char *state_text(const Dev *d) {
    return d->connected ? "Connected" : d->paired ? "Paired" : "New";
}

static const char *spinner(void) {
    static const char *sp[] = { "-", "\\", "|", "/" };
    return sp[(pSDL_GetTicks() / 200) % 4];
}

/* one line of text, cut with "..." to fit w pixels */
static void text_fit(int x, int y, const char *t, uint8_t c, int w) {
    char buf[96]; int max = w / 6;
    if (max < 2) return;
    if ((int)strlen(t) <= max) { ui_text(x, y, t, c, w); return; }
    snprintf(buf, sizeof buf, "%.*s..", max - 2, t);
    ui_text(x, y, buf, c, w);
}
static void text_center(int cx, int y, const char *t, uint8_t c, int w) {
    int max = w / 6, len = (int)strlen(t);
    int shown = len > max ? max : len;
    text_fit(cx - shown * 3, y, t, c, w);
}

/* a small rounded "chip" with text, for states */
static void chip(int x, int y, const char *t, int inverted) {
    int w = ui_text_w(t) + 6;
    if (inverted) ui_rrect(x, y, w, 11, 2, 255, 1); else ui_rrect(x, y, w, 11, 2, 0, 1);
    ui_text(x + 3, y + 1, t, inverted ? 0 : 255, 0);
}

/* ---- screens --------------------------------------------------------------------------- */
static void device_screen(const char *mac) {
    int sel = 0;
    for (;;) {
        Dev d; int found = 0;
        pthread_mutex_lock(&lock);
        for (int i = 0; i < ndev; i++) if (!strcmp(devs[i].mac, mac)) { d = devs[i]; found = 1; }
        pthread_mutex_unlock(&lock);
        if (!found) { memset(&d, 0, sizeof d); snprintf(d.mac, sizeof d.mac, "%s", mac); snprintf(d.name, sizeof d.name, "Bluetooth device"); }
        const char *acts[3]; int ids[3]; int na = 0;
        if (!d.paired) { acts[na] = "Pair and connect"; ids[na++] = JOB_PAIR; }
        else if (!d.connected) { acts[na] = "Connect"; ids[na++] = JOB_CONNECT; }
        else { acts[na] = "Disconnect"; ids[na++] = JOB_DISCONNECT; }
        if (d.paired || found) { acts[na] = "Forget device"; ids[na++] = JOB_FORGET; }
        if (sel >= na) sel = na - 1;

        int k = ui_key();
        if (k == K_QUIT || k == K_CLOSE) { ui_close(); exit(0); }
        if (k == K_BACK && !working()) return;
        if (k == K_UP && sel > 0) sel--;
        if (k == K_DOWN && sel < na - 1) sel++;
        int can = pending_job == JOB_NONE && (job == JOB_NONE || job == JOB_SCAN || job == JOB_REFRESH);
        if (k == K_OK && can) {
            start_job(ids[sel], d.mac);
            if (ids[sel] == JOB_FORGET) {
                while (working()) { ui_clear(255); ui_header("Bluetooth", NULL); text_center(UI_W / 2, 66, "Forgetting the device ...", 0, UI_W); ui_present(); pSDL_Delay(50); }
                return;
            }
        }

        int kd = dev_kind(&d);
        ui_clear(255);
        ui_header(icon_name(kd), NULL);
        /* left: big icon in a rounded frame */
        ui_rrect(6, 18, 60, 60, 3, 0, 0);
        draw_icon(kd, 12, 24, 2, 0, 255);
        if (d.have_rssi && !d.connected) draw_signal(52, 82, d.rssi, 0);
        /* right: name and state */
        int x = 74, w = UI_W - x - 4;
        char n1[64]; snprintf(n1, sizeof n1, "%s", d.name);
        if ((int)strlen(n1) * 6 > w) {
            /* two lines */
            int cut = w / 6; char l1[64], l2[64];
            snprintf(l1, sizeof l1, "%.*s", cut, n1);
            snprintf(l2, sizeof l2, "%s", n1 + cut);
            ui_text(x, 18, l1, 0, w); text_fit(x, 29, l2, 0, w);
        } else ui_text(x, 18, n1, 0, w);
        chip(x, 42, state_text(&d), d.connected);
        /* actions */
        int y = 60;
        for (int i = 0; i < na; i++) {
            if (i == sel) { ui_rrect(x - 2, y - 2, w + 4, 14, 2, 0, 1); ui_text(x + 2, y, acts[i], 255, w); }
            else { ui_rrect(x - 2, y - 2, w + 4, 14, 2, 0, 0); ui_text(x + 2, y, acts[i], 0, w); }
            y += 17;
        }
        if (working() && job != JOB_SCAN && job != JOB_REFRESH) { ui_fill(0, UI_H - 24, UI_W, 12, 230); ui_textf(4, UI_H - 23, 0, "Working ... %s (up to 40 s)", spinner()); }
        else if (pending_job != JOB_NONE) { ui_fill(0, UI_H - 24, UI_W, 12, 230); ui_textf(4, UI_H - 23, 0, "Waiting for the scan ... %s", spinner()); }
        else if (job_msg[0]) { ui_fill(0, UI_H - 24, UI_W, 12, 230); text_fit(4, UI_H - 23, job_msg, 0, UI_W - 8); }
        ui_footer("Ok: do it   Back: devices");
        ui_present();
        pSDL_Delay(40);
    }
}

/* the device grid: tile 0 is "Search", then one tile per device */
#define COLS 3
#define TW 84
#define TH 54
#define GX 1
#define GY 15

static void draw_tile(int idx, int sel, int top_row) {
    int row = idx / COLS - top_row, col = idx % COLS;
    if (row < 0 || row > 1) return;
    int x = GX + col * (TW + 1), y = GY + row * (TH + 2);
    int on = idx == sel;
    uint8_t fg = on ? 255 : 0, bg = on ? 0 : 255;
    if (on) ui_rrect(x, y, TW, TH, 3, 0, 1); else ui_rrect(x, y, TW, TH, 3, 0, 0);
    if (idx == 0) {
        draw_icon(IC_SCAN, x + (TW - 24) / 2, y + 5, 1, fg, bg);
        if (scan_left > 0) { char t[24]; snprintf(t, sizeof t, "Searching %s", spinner()); text_center(x + TW / 2, y + 32, t, fg, TW - 4); char t2[16]; snprintf(t2, sizeof t2, "%d s", scan_left); text_center(x + TW / 2, y + 42, t2, fg, TW - 4); }
        else { text_center(x + TW / 2, y + 32, adapter_ok ? "Search" : "Check again", fg, TW - 4); text_center(x + TW / 2, y + 42, "for devices", fg, TW - 4); }
        return;
    }
    Dev *d = &devs[idx - 1];
    int kd = dev_kind(d);
    draw_icon(kd, x + (TW - 24) / 2, y + 4, 1, fg, bg);
    if (d->connected) { ui_circle(x + TW - 9, y + 8, 3, fg, 1); }
    else if (d->paired) { ui_circle(x + TW - 9, y + 8, 3, fg, 0); }
    else if (d->have_rssi) draw_signal(x + TW - 16, y + 3, d->rssi, fg);
    text_center(x + TW / 2, y + 31, d->name, fg, TW - 6);
    text_center(x + TW / 2, y + 42, state_text(d), fg, TW - 6);
}

int main(void) {
    if (ui_open("Bluetooth") != 0) return 1;
    ui_log("bluetooth %s started", VERSION);
    pthread_t th;
    pthread_create(&th, NULL, worker, NULL);
    start_job(JOB_REFRESH, NULL);
    int sel = 0, top = 0;
    unsigned last_refresh = pSDL_GetTicks();
    for (;;) {
        int k = ui_key();
        if (k == K_QUIT || k == K_CLOSE || k == K_BACK) break;
        pthread_mutex_lock(&lock);
        int n = ndev + 1;
        if (k == K_LEFT && sel % COLS > 0) sel--;
        if (k == K_RIGHT && sel % COLS < COLS - 1 && sel + 1 < n) sel++;
        if (k == K_UP && sel >= COLS) sel -= COLS;
        if (k == K_DOWN) { if (sel + COLS < n) sel += COLS; else if (sel / COLS < (n - 1) / COLS) sel = n - 1; }
        if (sel >= n) sel = n - 1;
        char mac[18] = "";
        if (sel > 0) snprintf(mac, sizeof mac, "%s", devs[sel - 1].mac);
        pthread_mutex_unlock(&lock);
        if (k == K_OK) {
            if (sel == 0) { if (adapter_ok) start_job(JOB_SCAN, NULL); else start_job(JOB_REFRESH, NULL); }
            else { job_msg[0] = 0; device_screen(mac); }
        }
        if (!working() && pSDL_GetTicks() - last_refresh > 6000) { last_refresh = pSDL_GetTicks(); start_job(JOB_REFRESH, NULL); }
        if (sel / COLS < top) top = sel / COLS;
        if (sel / COLS > top + 1) top = sel / COLS - 1;

        ui_clear(255);
        char right[32];
        pthread_mutex_lock(&lock);
        int conn = 0; for (int i = 0; i < ndev; i++) conn += devs[i].connected;
        if (!adapter_ok) snprintf(right, sizeof right, "off");
        else if (conn) snprintf(right, sizeof right, "%d connected", conn);
        else snprintf(right, sizeof right, "%d device%s", ndev, ndev == 1 ? "" : "s");
        ui_header("Bluetooth", right);
        if (!adapter_ok && adapter_msg[0]) {
            draw_icon(IC_BT, 8, 30, 2, 0, 255);
            ui_wrap(66, 26, UI_W - 70, adapter_msg, 0);
        } else {
            for (int i = top * COLS; i < ndev + 1 && i < (top + 2) * COLS; i++) draw_tile(i, sel, top);
            /* more below / above */
            if (top > 0) { ui_line(UI_W - 6, GY + 2, UI_W - 3, GY - 1, 0); ui_line(UI_W - 3, GY - 1, UI_W, GY + 2, 0); }
            if ((top + 2) * COLS < ndev + 1) { ui_fill(UI_W / 2 - 3, UI_H - 15, 7, 1, 0); ui_fill(UI_W / 2 - 2, UI_H - 14, 5, 1, 0); ui_fill(UI_W / 2 - 1, UI_H - 13, 3, 1, 0); }
        }
        pthread_mutex_unlock(&lock);
        if (job_msg[0] && !working()) ui_footer(job_msg);
        else ui_footer(working() && scan_left == 0 && job != JOB_REFRESH ? "Working ..." : "Ok: open   Back: close");
        ui_present();
        pSDL_Delay(40);
    }
    ui_close();
    return 0;
}
