/* MP4 Player for the Flipper One in the Flipper Emulator.
 *
 * Lists the videos in the home folder (and a sample video with sound that comes with
 * the app), plays the chosen one on the panel (256x144) with its sound. Decoding is
 * done by a small LGPL build of FFmpeg linked into this program, so nothing has to be
 * installed on the Flipper. Picture and sound go through the device's own SDL2
 * (Wayland, PipeWire/PulseAudio/ALSA).
 *
 * Keys: Up/Down choose, Ok plays. While playing: Ok pause, Left/Right -10/+10 s,
 * Up/Down volume, Back to the list. Back in the list closes the app.
 *
 * SPDX-License-Identifier: MIT
 */
#include <dirent.h>
#include <strings.h>
#include <errno.h>
#include <math.h>
#include <sys/stat.h>
#include <time.h>
#include "ui.h"

#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/imgutils.h>
#include <libavutil/opt.h>
#include <libavutil/channel_layout.h>
#include <libswresample/swresample.h>
#include <libswscale/swscale.h>

#define VERSION "1.2"
#define MAXF 500

/* ---- file list ------------------------------------------------------------------------ */
typedef struct { char *path; char *label; } Entry;
static Entry files[MAXF];
static int nfiles;

static int is_video(const char *n) {
    const char *e = strrchr(n, '.');
    if (!e) return 0;
    const char *ext[] = { ".mp4", ".m4v", ".mov", ".mkv", ".webm", ".avi", ".ts", ".flv", ".ogv", ".mp3", ".m4a", NULL };
    for (int i = 0; ext[i]; i++) if (!strcasecmp(e, ext[i])) return 1;
    return 0;
}
static void add_file(const char *path, const char *label) {
    if (nfiles >= MAXF) return;
    files[nfiles].path = strdup(path);
    files[nfiles].label = strdup(label);
    nfiles++;
}
static void scan(const char *dir, int depth) {
    if (depth > 4 || nfiles >= MAXF) return;
    DIR *d = opendir(dir);
    if (!d) return;
    struct dirent *de;
    while ((de = readdir(d)) && nfiles < MAXF) {
        if (de->d_name[0] == '.') continue;
        char p[4096];
        snprintf(p, sizeof p, "%s/%s", dir, de->d_name);
        struct stat st;
        if (lstat(p, &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) {
            if (!strcmp(de->d_name, "Apps")) continue;  /* AppImages, never videos */
            scan(p, depth + 1);
        } else if (S_ISREG(st.st_mode) && is_video(de->d_name)) {
            add_file(p, de->d_name);
        }
    }
    closedir(d);
}
static int cmp_entry(const void *a, const void *b) {
    return strcasecmp(((const Entry *)a)->label, ((const Entry *)b)->label);
}

/* ---- sound ---------------------------------------------------------------------------- */
static SDL_AudioDeviceID adev;
static SDL_AudioSpec aspec;
static char snd_state[160] = "Sound: not started";

/* number of the emulator's sound card, for ALSA straight on the card */
static int virtio_card(void) {
    FILE *f = fopen("/proc/asound/cards", "r");
    char l[256]; int n = -1;
    if (!f) return -1;
    while (fgets(l, sizeof l, f)) {
        int c;
        if (sscanf(l, " %d [", &c) == 1 && strcasestr(l, "virtio")) { n = c; break; }
    }
    fclose(f);
    return n;
}

/* opening a device is not enough: some ways open fine and then never play (no speaker
 * behind them). Queue a little silence and see whether it is taken. */
static int device_plays(void) {
    Uint32 bytes = (Uint32)(aspec.freq * aspec.channels * 2 * 4 / 10);   /* 0.4 s */
    void *z = calloc(1, bytes);
    if (!z) return 0;
    pSDL_QueueAudio(adev, z, bytes);
    free(z);
    pSDL_PauseAudioDevice(adev, 0);
    Uint32 start = pSDL_GetTicks();
    while (pSDL_GetTicks() - start < 1500) {
        if (pSDL_GetQueuedAudioSize(adev) + bytes / 4 < bytes) { pSDL_ClearQueuedAudio(adev); return 1; }
        pSDL_Delay(50);
    }
    return 0;
}

static void sound_open(void) {
    ui_find_pipewire();
    char plug[48] = "plughw:0,0";
    int vc = virtio_card();
    if (vc >= 0) snprintf(plug, sizeof plug, "plughw:%d,0", vc);
    /* the device's default first, then each way SDL has; last ALSA straight on the
       emulator's sound card, for when the audio server does not play */
    const char *drv[] = { NULL, "pipewire", "pulseaudio", "alsa", "alsa" };
    const char *dev_env[] = { NULL, NULL, NULL, NULL, plug };
    char tried[140] = "";
    if (pSDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        snprintf(snd_state, sizeof snd_state, "No sound: %s", pSDL_GetError());
        return;
    }
    for (int i = 0; i < 5; i++) {
        if (dev_env[i]) setenv("AUDIODEV", dev_env[i], 1);
        if (i > 0) {
            pSDL_AudioQuit();
            if (pSDL_AudioInit(drv[i]) != 0) continue;
        }
        SDL_AudioSpec want; memset(&want, 0, sizeof want);
        want.freq = 48000; want.format = AUDIO_S16SYS; want.channels = 2; want.samples = 1024;
        adev = pSDL_OpenAudioDevice(NULL, 0, &want, &aspec, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE | SDL_AUDIO_ALLOW_CHANNELS_CHANGE);
        const char *cur = pSDL_GetCurrentAudioDriver();
        char name[64];
        snprintf(name, sizeof name, "%s%s%s", cur ? cur : "?", dev_env[i] ? " " : "", dev_env[i] ? dev_env[i] : "");
        if (adev && device_plays()) {
            snprintf(snd_state, sizeof snd_state, "Sound: %s, %d Hz", name, aspec.freq);
            ui_log("audio: %s %d Hz %d ch, plays", name, aspec.freq, aspec.channels);
            return;
        }
        if (adev) {
            ui_log("audio %s: opens but does not play", name);
            pSDL_CloseAudioDevice(adev); adev = 0;
        } else {
            ui_log("audio %s: %s", name, pSDL_GetError());
        }
        if (!strstr(tried, name)) { size_t l = strlen(tried); snprintf(tried + l, sizeof tried - l, "%s%s", l ? ", " : "", name); }
    }
    unsetenv("AUDIODEV");
    snprintf(snd_state, sizeof snd_state, "No sound (tried %s). See the Hardware tab in the File Manager.", tried[0] ? tried : "nothing");
}

/* ---- player --------------------------------------------------------------------------- */
typedef struct {
    AVFormatContext *fmt;
    AVFormatContext *afmt;  /* sound from a second file (YouTube gives picture and sound apart), or NULL */
    int veof, aeof;
    AVCodecContext *vdec, *adec;
    int vi, ai;
    struct SwsContext *sws;
    SwrContext *swr;
    AVFrame *frame;
    AVPacket *pkt;
    double duration;
    /* picture waiting to be shown */
    uint8_t pic[UI_H][UI_W][3];
    int pic_ready;
    double pic_pts;
    /* clock */
    double audio_end_pts;   /* pts of the end of what has been queued */
    double wall_start;      /* when there is no sound: wall clock base */
    double pause_at;
    int paused;
    int eof;
    int volume;             /* percent */
    double overlay_until;
    int skip_nonref;
    /* video packets wait here until the decoder takes them */
    AVPacket *vq[256];
    int vq_head, vq_len, vq_flush, vdone, dropped;
    char err[200];
} Player;

static double now_s(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}
static double ts_sec(AVStream *st, int64_t ts) {
    if (ts == AV_NOPTS_VALUE) return NAN;
    return ts * av_q2d(st->time_base);
}

static AVCodecContext *open_dec(AVFormatContext *fmt, int idx) {
    AVStream *st = fmt->streams[idx];
    const AVCodec *c = avcodec_find_decoder(st->codecpar->codec_id);
    if (!c) return NULL;
    AVCodecContext *ctx = avcodec_alloc_context3(c);
    if (!ctx) return NULL;
    avcodec_parameters_to_context(ctx, st->codecpar);
    ctx->pkt_timebase = st->time_base;
    if (c->type == AVMEDIA_TYPE_VIDEO) {
        /* the emulated Flipper is slow: decode on two threads and skip the deblocking */
        ctx->thread_count = 2;
        if (st->codecpar->width > 640) ctx->skip_loop_filter = AVDISCARD_ALL;
        ctx->flags2 |= AV_CODEC_FLAG2_FAST;
    }
    if (avcodec_open2(ctx, c, NULL) < 0) { avcodec_free_context(&ctx); return NULL; }
    return ctx;
}

static double play_clock(Player *p) {
    if (p->paused) return p->pause_at;
    if (adev && p->ai >= 0) {
        unsigned q = pSDL_GetQueuedAudioSize(adev);
        double bps = (double)aspec.freq * aspec.channels * 2;
        if (isnan(p->audio_end_pts)) return 0;
        return p->audio_end_pts - q / bps;
    }
    return now_s() - p->wall_start;
}

static void vq_clear(Player *p) {
    while (p->vq_len > 0) { av_packet_free(&p->vq[p->vq_head]); p->vq_head = (p->vq_head + 1) % 256; p->vq_len--; }
    p->vq_head = 0; p->vq_flush = 0; p->vdone = 0;
}

static void player_close(Player *p) {
    vq_clear(p);
    if (adev) pSDL_ClearQueuedAudio(adev);
    sws_freeContext(p->sws);
    swr_free(&p->swr);
    av_frame_free(&p->frame);
    av_packet_free(&p->pkt);
    avcodec_free_context(&p->vdec);
    avcodec_free_context(&p->adec);
    avformat_close_input(&p->fmt);
    avformat_close_input(&p->afmt);
}
static AVFormatContext *afmt_of(Player *p) { return p->afmt ? p->afmt : p->fmt; }

/* other apps that build this player in (YouTube) can give their own reader */
static AVIOContext *mp4_custom_io;
static AVIOContext *mp4_custom_io2;     /* reader for mp4_audio_path */
static const char *mp4_audio_path;      /* sound comes from this file instead */
static const char *mp4_title = "MP4 Player";
static int mp4_opened;  /* the file is open and its streams known */

static int player_open(Player *p, const char *path) {
    memset(p, 0, sizeof *p);
    p->vi = p->ai = -1; p->volume = 100; p->audio_end_pts = NAN;
    if (mp4_custom_io) {
        p->fmt = avformat_alloc_context();
        if (!p->fmt) { snprintf(p->err, sizeof p->err, "Out of memory."); return -1; }
        p->fmt->pb = mp4_custom_io;
    }
    int r = avformat_open_input(&p->fmt, path, NULL, NULL);
    if (r < 0) { av_strerror(r, p->err, sizeof p->err); return -1; }
    avformat_find_stream_info(p->fmt, NULL);
    mp4_opened = 1;
    p->vi = av_find_best_stream(p->fmt, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
    p->ai = av_find_best_stream(p->fmt, AVMEDIA_TYPE_AUDIO, -1, -1, NULL, 0);
    if (mp4_audio_path) {
        p->ai = -1;
        p->afmt = avformat_alloc_context();
        if (p->afmt && mp4_custom_io2) p->afmt->pb = mp4_custom_io2;
        if (p->afmt && avformat_open_input(&p->afmt, mp4_audio_path, NULL, NULL) == 0) {
            avformat_find_stream_info(p->afmt, NULL);
            p->ai = av_find_best_stream(p->afmt, AVMEDIA_TYPE_AUDIO, -1, -1, NULL, 0);
            for (unsigned i = 0; i < p->afmt->nb_streams; i++)
                if ((int)i != p->ai) p->afmt->streams[i]->discard = AVDISCARD_ALL;
        } else {
            ui_log("sound file %s could not be opened", mp4_audio_path);
            p->afmt = NULL;  /* avformat_open_input frees it on failure */
        }
    }
    if (p->vi >= 0 && (p->fmt->streams[p->vi]->disposition & AV_DISPOSITION_ATTACHED_PIC)) p->vi = -1;
    if (p->vi >= 0 && !(p->vdec = open_dec(p->fmt, p->vi))) p->vi = -1;
    if (p->ai >= 0 && !(p->adec = open_dec(afmt_of(p), p->ai))) p->ai = -1;
    if (p->vi < 0 && p->ai < 0) { snprintf(p->err, sizeof p->err, "No picture or sound this app can decode."); return -1; }
    for (unsigned i = 0; i < p->fmt->nb_streams; i++)
        if ((int)i != p->vi && (p->afmt || (int)i != p->ai)) p->fmt->streams[i]->discard = AVDISCARD_ALL;
    if (p->ai >= 0 && adev) {
        AVChannelLayout out; av_channel_layout_default(&out, aspec.channels);
        if (swr_alloc_set_opts2(&p->swr, &out, AV_SAMPLE_FMT_S16, aspec.freq,
                                &p->adec->ch_layout, p->adec->sample_fmt, p->adec->sample_rate, 0, NULL) < 0 || swr_init(p->swr) < 0) {
            swr_free(&p->swr);
        }
    }
    p->frame = av_frame_alloc();
    p->pkt = av_packet_alloc();
    p->duration = p->fmt->duration > 0 ? p->fmt->duration / (double)AV_TIME_BASE : 0;
    if (p->afmt && p->afmt->duration > 0 && p->afmt->duration / (double)AV_TIME_BASE > p->duration)
        p->duration = p->afmt->duration / (double)AV_TIME_BASE;
    p->wall_start = now_s();
    p->overlay_until = now_s() + 3;
    return 0;
}

/* scale a decoded picture into the panel, keeping its shape (black bars) */
static void put_picture(Player *p, AVFrame *f) {
    int sw = f->width, sh = f->height;
    if (sw <= 0 || sh <= 0) return;
    double sar = f->sample_aspect_ratio.num > 0 ? av_q2d(f->sample_aspect_ratio) : 1.0;
    double aspect = sw * sar / sh;
    int dw = UI_W, dh = (int)lround(UI_W / aspect);
    if (dh > UI_H) { dh = UI_H; dw = (int)lround(UI_H * aspect); }
    dw &= ~1; dh &= ~1;
    if (dw < 2) dw = 2;
    if (dh < 2) dh = 2;
    p->sws = sws_getCachedContext(p->sws, sw, sh, f->format, dw, dh, AV_PIX_FMT_RGB24, SWS_FAST_BILINEAR, NULL, NULL, NULL);
    if (!p->sws) return;
    memset(p->pic, 0, sizeof p->pic);
    int ox = (UI_W - dw) / 2, oy = (UI_H - dh) / 2;
    uint8_t *dst[4] = { &p->pic[oy][ox][0], NULL, NULL, NULL };
    int dstride[4] = { UI_W * 3, 0, 0, 0 };
    sws_scale(p->sws, (const uint8_t *const *)f->data, f->linesize, 0, sh, dst, dstride);
    p->pic_ready = 1;
}

static void queue_audio(Player *p, AVFrame *f) {
    if (!adev || !p->swr) return;
    double pts = ts_sec(afmt_of(p)->streams[p->ai], f->best_effort_timestamp);
    int outn = swr_get_out_samples(p->swr, f->nb_samples);
    if (outn <= 0) return;
    int16_t *buf = malloc((size_t)outn * aspec.channels * 2);
    if (!buf) return;
    uint8_t *out[1] = { (uint8_t *)buf };
    int n = swr_convert(p->swr, out, outn, (const uint8_t **)f->extended_data, f->nb_samples);
    if (n > 0) {
        if (p->volume != 100)
            for (int i = 0; i < n * aspec.channels; i++) {
                int v = buf[i] * p->volume / 100;
                buf[i] = v > 32767 ? 32767 : v < -32768 ? -32768 : v;
            }
        pSDL_QueueAudio(adev, buf, (Uint32)n * aspec.channels * 2);
        double len = (double)n / aspec.freq;
        if (!isnan(pts)) p->audio_end_pts = pts + len;
        else if (!isnan(p->audio_end_pts)) p->audio_end_pts += len;
        else p->audio_end_pts = len;
    }
    free(buf);
}

/* takes pictures out of the video decoder until one is ready to be shown */
static void pull_video(Player *p) {
    if (!p->vdec) return;
    double clock = play_clock(p);
    while (!p->pic_ready && !p->vdone) {
        int r = avcodec_receive_frame(p->vdec, p->frame);
        if (r == 0) {
            double pts = ts_sec(p->fmt->streams[p->vi], p->frame->best_effort_timestamp);
            int late = !isnan(pts) && pts < clock - 0.15;
            /* far behind: let the decoder skip pictures nothing else depends on */
            p->skip_nonref = !isnan(pts) && pts < clock - 0.5;
            p->vdec->skip_frame = p->skip_nonref ? AVDISCARD_NONREF : AVDISCARD_DEFAULT;
            if (late && p->dropped < 8 && (p->vq_len > 0 || !p->eof)) { p->dropped++; av_frame_unref(p->frame); continue; }
            p->dropped = 0;
            put_picture(p, p->frame);
            p->pic_pts = isnan(pts) ? clock : pts;
            av_frame_unref(p->frame);
            break;
        }
        if (r == AVERROR_EOF) { p->vdone = 1; break; }
        /* the decoder wants input */
        if (p->vq_len > 0) {
            AVPacket *pk = p->vq[p->vq_head];
            if (avcodec_send_packet(p->vdec, pk) == AVERROR(EAGAIN)) break;
            av_packet_free(&pk);
            p->vq_head = (p->vq_head + 1) % 256; p->vq_len--;
        } else if (p->vq_flush) {
            avcodec_send_packet(p->vdec, NULL);
            p->vq_flush = 0;
        } else break;
    }
}

/* the same with picture and sound in two files */
static void feed_split(Player *p) {
    double bps = adev ? (double)aspec.freq * aspec.channels * 2 : 1;
    for (int guard = 0; guard < 64; guard++) {
        pull_video(p);
        int need_audio = adev && p->ai >= 0 && !p->aeof && pSDL_GetQueuedAudioSize(adev) < 0.6 * bps;
        int need_video = p->vi >= 0 && !p->veof && !p->pic_ready && !p->vdone && p->vq_len == 0 && !p->vq_flush;
        if (!need_audio && !need_video) break;
        if (need_video) {
            int r = av_read_frame(p->fmt, p->pkt);
            if (r < 0) { p->veof = 1; p->vq_flush = 1; }
            else {
                if (p->pkt->stream_index == p->vi && p->vq_len < 256) { p->vq[(p->vq_head + p->vq_len) % 256] = av_packet_clone(p->pkt); p->vq_len++; }
                av_packet_unref(p->pkt);
            }
        }
        if (need_audio) {
            int r = av_read_frame(p->afmt, p->pkt);
            if (r < 0) {
                p->aeof = 1;
                avcodec_send_packet(p->adec, NULL);
                while (avcodec_receive_frame(p->adec, p->frame) == 0) { queue_audio(p, p->frame); av_frame_unref(p->frame); }
            } else {
                if (p->pkt->stream_index == p->ai && avcodec_send_packet(p->adec, p->pkt) == 0)
                    while (avcodec_receive_frame(p->adec, p->frame) == 0) { queue_audio(p, p->frame); av_frame_unref(p->frame); }
                av_packet_unref(p->pkt);
            }
        }
    }
    p->eof = (p->vi < 0 || p->veof) && (p->ai < 0 || !adev || p->aeof);
}

/* reads and decodes until there is a picture to show and enough sound queued */
static void feed(Player *p) {
    if (p->afmt) { feed_split(p); return; }
    double bps = adev ? (double)aspec.freq * aspec.channels * 2 : 1;
    for (int guard = 0; guard < 64; guard++) {
        pull_video(p);
        int need_audio = adev && p->ai >= 0 && pSDL_GetQueuedAudioSize(adev) < 0.6 * bps;
        int need_video = p->vi >= 0 && !p->pic_ready && !p->vdone && p->vq_len == 0 && !p->vq_flush;
        if (p->eof || (!need_audio && !need_video)) return;
        int r = av_read_frame(p->fmt, p->pkt);
        if (r < 0) {
            p->eof = 1;
            p->vq_flush = 1;
            if (p->adec) {
                avcodec_send_packet(p->adec, NULL);
                while (avcodec_receive_frame(p->adec, p->frame) == 0) { queue_audio(p, p->frame); av_frame_unref(p->frame); }
            }
            continue;
        }
        if (p->pkt->stream_index == p->vi) {
            if (p->vq_len == 256) {  /* should not happen: drop the oldest */
                av_packet_free(&p->vq[p->vq_head]); p->vq_head = (p->vq_head + 1) % 256; p->vq_len--;
            }
            p->vq[(p->vq_head + p->vq_len) % 256] = av_packet_clone(p->pkt);
            p->vq_len++;
        } else if (p->pkt->stream_index == p->ai) {
            if (avcodec_send_packet(p->adec, p->pkt) == 0)
                while (avcodec_receive_frame(p->adec, p->frame) == 0) { queue_audio(p, p->frame); av_frame_unref(p->frame); }
        }
        av_packet_unref(p->pkt);
    }
}

static void seek(Player *p, double delta) {
    double t = play_clock(p) + delta;
    if (t < 0) t = 0;
    if (p->duration > 0 && t > p->duration - 1) t = p->duration - 1;
    if (t < 0) t = 0;
    if (av_seek_frame(p->fmt, -1, (int64_t)(t * AV_TIME_BASE), AVSEEK_FLAG_BACKWARD) < 0) return;
    if (p->afmt) av_seek_frame(p->afmt, -1, (int64_t)(t * AV_TIME_BASE), AVSEEK_FLAG_BACKWARD);
    p->veof = p->aeof = 0;
    vq_clear(p);
    if (p->vdec) avcodec_flush_buffers(p->vdec);
    if (p->adec) avcodec_flush_buffers(p->adec);
    if (adev) pSDL_ClearQueuedAudio(adev);
    p->audio_end_pts = NAN;
    p->pic_ready = 0;
    p->eof = 0;
    p->wall_start = now_s() - t;
    if (p->paused) p->pause_at = t;
}

static void fmt_time(char *b, size_t n, double s) {
    if (isnan(s) || s < 0) s = 0;
    int t = (int)s;
    snprintf(b, n, "%d:%02d", t / 60, t % 60);
}

static void draw_player(Player *p, const char *name, int show_pic) {
    if (show_pic) memcpy(ui.fb, p->pic, sizeof ui.fb);
    if (p->vi < 0) {
        ui_clear(0);
        ui_text(8, 50, "Sound only", 255, 0);
        ui_text(8, 64, name, 255, UI_W - 16);
    }
    double t = now_s();
    if (p->paused || t < p->overlay_until || p->vi < 0) {
        char a[16], b[16], line[80];
        double c = play_clock(p);
        fmt_time(a, sizeof a, c); fmt_time(b, sizeof b, p->duration);
        ui_fill(0, UI_H - 24, UI_W, 24, 0);
        int bar = p->duration > 0 ? (int)(c / p->duration * (UI_W - 8)) : 0;
        if (bar < 0) bar = 0;
        if (bar > UI_W - 8) bar = UI_W - 8;
        ui_rect(4, UI_H - 22, UI_W - 8, 5, 255);
        ui_fill(4, UI_H - 22, bar, 5, 255);
        snprintf(line, sizeof line, "%s %s / %s  Vol %d%%", p->paused ? "||" : ">", a, b, p->volume);
        ui_text(4, UI_H - 13, line, 255, UI_W - 8);
        if (!adev && p->ai >= 0) { ui_fill(0, 0, UI_W, 12, 0); ui_text(2, 1, snd_state, 255, UI_W - 4); }
    }
}

/* plays one file; returns when the user goes back or the file ends */
static void play(const char *path, const char *name) {
    Player p;
    if (player_open(&p, path) != 0) {
        double until = now_s() + 4;
        while (now_s() < until) {
            ui_clear(255); ui_header(mp4_title, NULL);
            ui_wrap(4, 18, UI_W - 8, name, 0);
            ui_wrap(4, 44, UI_W - 8, p.err, 0);
            ui_present();
            int k = ui_key();
            if (k == K_BACK || k == K_OK || k == K_QUIT || k == K_CLOSE) break;
            pSDL_Delay(30);
        }
        player_close(&p);
        return;
    }
    ui_log("play %s (video %d, audio %d, %.1f s)", path, p.vi, p.ai, p.duration);
    int shown = 0;
    unsigned last_q = 0;
    double since = 0;
    for (;;) {
        int k;
        while ((k = ui_key()) != K_NONE) {
            if (k == K_QUIT || k == K_CLOSE) { player_close(&p); ui_close(); exit(0); }
            if (k == K_BACK) { player_close(&p); return; }
            p.overlay_until = now_s() + 3;
            if (k == K_OK) {
                if (!p.paused) { p.pause_at = play_clock(&p); p.paused = 1; if (adev) pSDL_PauseAudioDevice(adev, 1); }
                else { p.paused = 0; p.wall_start = now_s() - p.pause_at; if (adev) pSDL_PauseAudioDevice(adev, 0); }
            }
            if (k == K_LEFT) seek(&p, -10);
            if (k == K_RIGHT) seek(&p, 10);
            if (k == K_UP && p.volume < 200) p.volume += 10;
            if (k == K_DOWN && p.volume > 0) p.volume -= 10;
        }
        /* sound taken since the last round (measured before new sound is queued) */
        if (adev && !p.paused) {
            unsigned q0 = pSDL_GetQueuedAudioSize(adev);
            if (q0 == 0 || q0 < last_q || since == 0) since = now_s();
        }
        if (!p.paused) feed(&p);
        /* sound that stops being taken would stop the picture too (the clock is the
           sound): then go on without sound, on the wall clock */
        /* test: MP4_TEST_STALL=1 stops the sound device after one second */
        if (adev && getenv("MP4_TEST_STALL") && play_clock(&p) > 1.0) pSDL_PauseAudioDevice(adev, 1);
        if (p.paused) since = 0;
        if (adev && !p.paused && p.ai >= 0) {
            unsigned q = pSDL_GetQueuedAudioSize(adev);
            double t = now_s();
            last_q = q;
            if (q > 0 && t - since > 2.0) {
                double c = play_clock(&p);
                ui_log("audio stopped playing at %.1f s, going on without sound", c);
                pSDL_ClearQueuedAudio(adev); pSDL_CloseAudioDevice(adev); adev = 0;
                snprintf(snd_state, sizeof snd_state, "Sound stopped playing - the video goes on without it.");
                p.overlay_until = t + 6;
                p.wall_start = t - c;
                swr_free(&p.swr);
                since = 0;
            }
        }
        double clock = play_clock(&p);
        if (p.pic_ready && (p.paused || p.pic_pts <= clock + 0.02)) {
            draw_player(&p, name, 1);
            shown = 1;
            if (!p.paused) p.pic_ready = 0;
        } else if (shown || p.vi < 0) {
            draw_player(&p, name, shown);
        } else {
            ui_clear(0); ui_text(8, 66, "Loading ...", 255, 0);
        }
        ui_present();
        int video_done = p.vi < 0 || (p.vdone && !p.pic_ready);
        int audio_done = !adev || p.ai < 0 || pSDL_GetQueuedAudioSize(adev) == 0;
        if (p.eof && video_done && audio_done) break;
        pSDL_Delay(p.paused ? 30 : 5);
    }
    player_close(&p);
}

/* ---- list ----------------------------------------------------------------------------- */
#ifndef MP4_EMBED
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    const char *appdir = getenv("APPDIR");
    const char *home = getenv("HOME");
    char sample[4096];
    av_log_set_level(AV_LOG_ERROR);
    if (ui_open("MP4 Player") != 0) return 1;
    sound_open();
    ui_log("mp4-player %s started, %s", VERSION, snd_state);
    if (appdir) {
        snprintf(sample, sizeof sample, "%s/usr/share/mp4-player/sample.mp4", appdir);
        if (access(sample, R_OK) == 0) add_file(sample, "Sample video (sound test)");
    }
    int first_user = nfiles;
    scan(home && *home ? home : "/home/user", 0);
    qsort(files + first_user, nfiles - first_user, sizeof(Entry), cmp_entry);
    int sel = 0, top = 0;
    const int ROW = 11, Y0 = 15, ROWS = (UI_H - Y0 - 24) / ROW;
    for (;;) {
        int k = ui_key();
        if (k == K_QUIT || k == K_CLOSE || k == K_BACK) break;
        if (k == K_UP && sel > 0) sel--;
        if (k == K_DOWN && sel < nfiles - 1) sel++;
        if (k == K_OK && nfiles > 0) { play(files[sel].path, files[sel].label); continue; }
        if (sel < top) top = sel;
        if (sel >= top + ROWS) top = sel - ROWS + 1;
        ui_clear(255);
        char right[24]; snprintf(right, sizeof right, "%d/%d", nfiles ? sel + 1 : 0, nfiles);
        ui_header("MP4 Player", right);
        if (nfiles == 0) {
            ui_wrap(4, 20, UI_W - 8, "No videos found. Put .mp4 files into Files (File Manager on the PC) and open the app again.", 0);
        }
        for (int i = top; i < nfiles && i < top + ROWS; i++) {
            int y = Y0 + (i - top) * ROW;
            if (i == sel) { ui_fill(0, y - 1, UI_W, ROW, 0); ui_text(4, y, files[i].label, 255, UI_W - 8); }
            else ui_text(4, y, files[i].label, 0, UI_W - 8);
        }
        ui_fill(0, UI_H - 23, UI_W, 11, 230);
        ui_text(3, UI_H - 22, snd_state, 0, UI_W - 6);
        ui_footer("Ok: play   Back: close");
        ui_present();
        pSDL_Delay(30);
    }
    ui_close();
    return 0;
}
#endif
