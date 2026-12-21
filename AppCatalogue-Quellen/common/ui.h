/* Small UI layer for Flipper One apps of the Flipper Emulator.
 *
 * The panel is 256x144. Apps draw into an RGB framebuffer here and show it through the
 * device's own SDL2 (loaded at run time, like the Mic test app), so the app carries no
 * graphics library. The panel's buttons arrive as keys: the D-pad as arrows, Ok as
 * Return, Back as Backspace, the soft keys as z x c v b, Close as Escape.
 *
 * Testing on a PC: APP_SHOT=<file.ppm> writes the frame after APP_SHOT_FRAMES frames
 * (default 30) and quits; APP_KEYS="down,down,ok" feeds keys, one every 10 frames.
 *
 * SPDX-License-Identifier: MIT
 */
#ifndef FE_UI_H
#define FE_UI_H

#include <dlfcn.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <SDL2/SDL.h>
#include "font6x10.h"

#define UI_W 256
#define UI_H 144

enum { K_NONE = 0, K_UP, K_DOWN, K_LEFT, K_RIGHT, K_OK, K_BACK, K_CLOSE, K_Z, K_X, K_C, K_V, K_B, K_QUIT, K_CHAR };

#define SDLFN(name) static __typeof__(&name) p##name
SDLFN(SDL_Init); SDLFN(SDL_InitSubSystem); SDLFN(SDL_QuitSubSystem); SDLFN(SDL_GetError);
SDLFN(SDL_CreateWindow); SDLFN(SDL_CreateRenderer); SDLFN(SDL_RenderSetLogicalSize);
SDLFN(SDL_CreateTexture); SDLFN(SDL_UpdateTexture); SDLFN(SDL_RenderClear); SDLFN(SDL_RenderCopy);
SDLFN(SDL_RenderPresent); SDLFN(SDL_PollEvent); SDLFN(SDL_Delay); SDLFN(SDL_GetTicks); SDLFN(SDL_Quit);
SDLFN(SDL_SetHint); SDLFN(SDL_GetNumAudioDrivers); SDLFN(SDL_GetAudioDriver); SDLFN(SDL_AudioInit);
SDLFN(SDL_AudioQuit); SDLFN(SDL_GetCurrentAudioDriver); SDLFN(SDL_OpenAudioDevice); SDLFN(SDL_QueueAudio);
SDLFN(SDL_GetQueuedAudioSize); SDLFN(SDL_ClearQueuedAudio); SDLFN(SDL_PauseAudioDevice);
SDLFN(SDL_CloseAudioDevice);

typedef struct {
    uint8_t fb[UI_H][UI_W][3];
    SDL_Window *win;
    SDL_Renderer *ren;
    SDL_Texture *tex;
    void *lib;
    const char *shot;
    int shot_frames, frame;
    const char *keys;      /* APP_KEYS test script */
    int dirty;
    int text_mode;         /* letters, digits and space come as K_CHAR (ui.ch) */
    int ch;
} Ui;

static Ui ui;

static void ui_log(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    vfprintf(stderr, fmt, ap); fputc('\n', stderr);
    va_end(ap);
}

static int ui_load_sdl(void) {
    const char *names[] = { "libSDL2-2.0.so.0", "libSDL2.so", NULL };
    for (int i = 0; names[i] && !ui.lib; i++) ui.lib = dlopen(names[i], RTLD_NOW | RTLD_GLOBAL);
    if (!ui.lib) { ui_log("libSDL2 not found: %s", dlerror()); return -1; }
#define LOAD(name) do { p##name = (__typeof__(p##name))dlsym(ui.lib, #name); if (!p##name) { ui_log(#name " missing"); return -1; } } while (0)
    LOAD(SDL_Init); LOAD(SDL_InitSubSystem); LOAD(SDL_QuitSubSystem); LOAD(SDL_GetError);
    LOAD(SDL_CreateWindow); LOAD(SDL_CreateRenderer); LOAD(SDL_RenderSetLogicalSize);
    LOAD(SDL_CreateTexture); LOAD(SDL_UpdateTexture); LOAD(SDL_RenderClear); LOAD(SDL_RenderCopy);
    LOAD(SDL_RenderPresent); LOAD(SDL_PollEvent); LOAD(SDL_Delay); LOAD(SDL_GetTicks); LOAD(SDL_Quit);
    LOAD(SDL_SetHint); LOAD(SDL_GetNumAudioDrivers); LOAD(SDL_GetAudioDriver); LOAD(SDL_AudioInit);
    LOAD(SDL_AudioQuit); LOAD(SDL_GetCurrentAudioDriver); LOAD(SDL_OpenAudioDevice); LOAD(SDL_QueueAudio);
    LOAD(SDL_GetQueuedAudioSize); LOAD(SDL_ClearQueuedAudio); LOAD(SDL_PauseAudioDevice);
    LOAD(SDL_CloseAudioDevice);
#undef LOAD
    return 0;
}

static int ui_open(const char *title) {
    ui.shot = getenv("APP_SHOT");
    ui.shot_frames = getenv("APP_SHOT_FRAMES") ? atoi(getenv("APP_SHOT_FRAMES")) : 30;
    ui.keys = getenv("APP_KEYS");
    if (ui_load_sdl() != 0) return -1;
    if (pSDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) { ui_log("SDL_Init: %s", pSDL_GetError()); return -1; }
    ui.win = pSDL_CreateWindow(title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, UI_W, UI_H, 0);
    if (!ui.win) { ui_log("SDL_CreateWindow: %s", pSDL_GetError()); return -1; }
    ui.ren = pSDL_CreateRenderer(ui.win, -1, SDL_RENDERER_SOFTWARE);
    if (!ui.ren) ui.ren = pSDL_CreateRenderer(ui.win, -1, 0);
    if (!ui.ren) { ui_log("SDL_CreateRenderer: %s", pSDL_GetError()); return -1; }
    pSDL_RenderSetLogicalSize(ui.ren, UI_W, UI_H);
    ui.tex = pSDL_CreateTexture(ui.ren, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, UI_W, UI_H);
    if (!ui.tex) { ui_log("SDL_CreateTexture: %s", pSDL_GetError()); return -1; }
    return 0;
}

static void ui_close(void) {
    if (ui.lib) pSDL_Quit();
}

/* ---- drawing --------------------------------------------------------------------------- */
static void ui_fill(int x, int y, int w, int h, uint8_t c) {
    for (int j = y; j < y + h; j++) {
        if (j < 0 || j >= UI_H) continue;
        for (int i = x; i < x + w; i++) {
            if (i < 0 || i >= UI_W) continue;
            ui.fb[j][i][0] = ui.fb[j][i][1] = ui.fb[j][i][2] = c;
        }
    }
}
static void ui_clear(uint8_t c) { memset(ui.fb, c, sizeof ui.fb); }
static void ui_rect(int x, int y, int w, int h, uint8_t c) {
    ui_fill(x, y, w, 1, c); ui_fill(x, y + h - 1, w, 1, c);
    ui_fill(x, y, 1, h, c); ui_fill(x + w - 1, y, 1, h, c);
}

static void ui_px(int x, int y, uint8_t c) {
    if (x >= 0 && x < UI_W && y >= 0 && y < UI_H) ui.fb[y][x][0] = ui.fb[y][x][1] = ui.fb[y][x][2] = c;
}
static void ui_line(int x0, int y0, int x1, int y1, uint8_t c) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1, dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1, err = dx + dy;
    for (;;) {
        ui_px(x0, y0, c);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}
/* circle outline (and filled disc) */
static void ui_circle(int cx, int cy, int r, uint8_t c, int fill) {
    for (int y = -r; y <= r; y++)
        for (int x = -r; x <= r; x++) {
            int d = x * x + y * y;
            if (fill ? d <= r * r + r : (d <= r * r + r && d >= (r - 1) * (r - 1) + (r - 1))) ui_px(cx + x, cy + y, c);
        }
}
/* rectangle with rounded corners (radius 1..3), outline or filled */
static void ui_rrect(int x, int y, int w, int h, int rad, uint8_t c, int fill) {
    if (fill) {
        ui_fill(x + rad, y, w - 2 * rad, h, c);
        ui_fill(x, y + rad, w, h - 2 * rad, c);
        ui_circle(x + rad, y + rad, rad, c, 1); ui_circle(x + w - 1 - rad, y + rad, rad, c, 1);
        ui_circle(x + rad, y + h - 1 - rad, rad, c, 1); ui_circle(x + w - 1 - rad, y + h - 1 - rad, rad, c, 1);
        return;
    }
    ui_fill(x + rad, y, w - 2 * rad, 1, c); ui_fill(x + rad, y + h - 1, w - 2 * rad, 1, c);
    ui_fill(x, y + rad, 1, h - 2 * rad, c); ui_fill(x + w - 1, y + rad, 1, h - 2 * rad, c);
    if (rad >= 1) {
        ui_px(x + 1, y + 1, c); ui_px(x + w - 2, y + 1, c); ui_px(x + 1, y + h - 2, c); ui_px(x + w - 2, y + h - 2, c);
    }
    if (rad >= 3) {
        ui_px(x + 2, y + 1, c); ui_px(x + 1, y + 2, c); ui_px(x + w - 3, y + 1, c); ui_px(x + w - 2, y + 2, c);
        ui_px(x + 2, y + h - 2, c); ui_px(x + 1, y + h - 3, c); ui_px(x + w - 3, y + h - 2, c); ui_px(x + w - 2, y + h - 3, c);
    }
}

/* UTF-8 to Latin-1 for the font; other characters become '?'. Returns the next index. */
static int ui_next_char(const unsigned char *s, int i, int *out) {
    unsigned c = s[i];
    if (c < 0x80) { *out = c; return i + 1; }
    if ((c & 0xE0) == 0xC0 && s[i + 1]) {
        unsigned v = ((c & 0x1F) << 6) | (s[i + 1] & 0x3F);
        *out = v < 256 ? (int)v : '?'; return i + 2;
    }
    int n = (c & 0xF0) == 0xE0 ? 3 : (c & 0xF8) == 0xF0 ? 4 : 1;
    for (int k = 1; k < n && s[i + k]; k++) {}
    *out = '?';
    return i + n;
}

/* draws text, clipped to max_w pixels (0 = no limit); returns the width drawn */
static int ui_text(int x, int y, const char *text, uint8_t c, int max_w) {
    const unsigned char *s = (const unsigned char *)text;
    int i = 0, cx = x;
    while (s[i]) {
        int ch; i = ui_next_char(s, i, &ch);
        if (ch < 32 || ch > 255 || (ch >= 127 && ch < 160)) ch = '?';
        if (max_w && cx + 6 > x + max_w) break;
        const unsigned char *g = FONT6X10[ch - 32];
        for (int r = 0; r < 10; r++)
            for (int b = 0; b < 6; b++)
                if (g[r] & (0x80 >> b)) {
                    int px = cx + b, py = y + r;
                    if (px >= 0 && px < UI_W && py >= 0 && py < UI_H) ui.fb[py][px][0] = ui.fb[py][px][1] = ui.fb[py][px][2] = c;
                }
        cx += 6;
    }
    return cx - x;
}
static int ui_text_w(const char *text) {
    const unsigned char *s = (const unsigned char *)text; int i = 0, n = 0, ch;
    while (s[i]) { i = ui_next_char(s, i, &ch); n++; }
    return n * 6;
}
static void ui_textf(int x, int y, uint8_t c, const char *fmt, ...) {
    char buf[256]; va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    ui_text(x, y, buf, c, 0);
}
/* word-wrapped text in a box; returns the next y */
static int ui_wrap(int x, int y, int w, const char *text, uint8_t c) {
    char line[128]; int cols = w / 6; const char *p = text;
    if (cols > 127) cols = 127;
    while (*p) {
        int n = 0, last_space = -1;
        while (p[n] && p[n] != '\n' && n < cols) { if (p[n] == ' ') last_space = n; n++; }
        int take = n;
        if (p[n] && p[n] != '\n' && last_space > 0) take = last_space;
        memcpy(line, p, take); line[take] = 0;
        ui_text(x, y, line, c, w);
        y += 11;
        p += take;
        while (*p == ' ') p++;
        if (*p == '\n') p++;
    }
    return y;
}
/* header bar like the panel's own screens: dark strip with a title */
static void ui_header(const char *title, const char *right) {
    ui_fill(0, 0, UI_W, 13, 0);
    ui_text(3, 2, title, 255, UI_W - 6 - (right ? ui_text_w(right) + 6 : 0));
    if (right) ui_text(UI_W - 3 - ui_text_w(right), 2, right, 255, 0);
}
/* footer with the soft key hints */
static void ui_footer(const char *hint) {
    ui_fill(0, UI_H - 12, UI_W, 12, 0);
    ui_text(3, UI_H - 11, hint, 255, UI_W - 6);
}

static void ui_shot_write(void) {
    FILE *f = fopen(ui.shot, "wb");
    if (!f) return;
    fprintf(f, "P6\n%d %d\n255\n", UI_W, UI_H);
    fwrite(ui.fb, 1, sizeof ui.fb, f);
    fclose(f);
}

static void ui_present(void) {
    pSDL_UpdateTexture(ui.tex, NULL, ui.fb, UI_W * 3);
    pSDL_RenderClear(ui.ren);
    pSDL_RenderCopy(ui.ren, ui.tex, NULL, NULL);
    pSDL_RenderPresent(ui.ren);
    ui.frame++;
    if (ui.shot && ui.frame >= ui.shot_frames) { ui_shot_write(); ui_close(); exit(0); }
}

static int ui_map_key(SDL_Keycode k) {
    switch (k) {
    case SDLK_UP: return K_UP;
    case SDLK_DOWN: return K_DOWN;
    case SDLK_LEFT: return K_LEFT;
    case SDLK_RIGHT: return K_RIGHT;
    case SDLK_RETURN: case SDLK_KP_ENTER: case SDLK_SPACE: return K_OK;
    case SDLK_BACKSPACE: return K_BACK;
    case SDLK_ESCAPE: return K_CLOSE;
    case SDLK_z: return K_Z;
    case SDLK_x: return K_X;
    case SDLK_c: return K_C;
    case SDLK_v: return K_V;
    case SDLK_b: return K_B;
    default: return K_NONE;
    }
}

/* next key press (K_NONE if none waiting) */
static int ui_key(void) {
    SDL_Event ev;
    if (ui.keys && *ui.keys && ui.frame % 10 == 9) {
        static int last_frame = -1;
        if (last_frame != ui.frame) {
            last_frame = ui.frame;
            const char *e = strchr(ui.keys, ','); size_t n = e ? (size_t)(e - ui.keys) : strlen(ui.keys);
            char k[16] = { 0 }; if (n < sizeof k) memcpy(k, ui.keys, n);
            ui.keys = e ? e + 1 : ui.keys + n;
            static const struct { const char *n; int k; } map[] = {
                { "up", K_UP }, { "down", K_DOWN }, { "left", K_LEFT }, { "right", K_RIGHT },
                { "ok", K_OK }, { "back", K_BACK }, { "z", K_Z }, { "x", K_X }, { "c", K_C }, { "wait", K_NONE } };
            if (!strncmp(k, "ch:", 3) && k[3]) { ui.ch = k[3] == '_' ? ' ' : k[3]; return K_CHAR; }
            for (size_t m = 0; m < sizeof map / sizeof map[0]; m++)
                if (!strcmp(k, map[m].n)) return map[m].k;
            return K_NONE;
        }
    }
    while (pSDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) return K_QUIT;
        if (ev.type == SDL_KEYDOWN) {
            SDL_Keycode sym = ev.key.keysym.sym;
            if (ui.text_mode && ((sym >= SDLK_a && sym <= SDLK_z) || (sym >= SDLK_0 && sym <= SDLK_9) || sym == SDLK_SPACE || sym == SDLK_MINUS)) {
                ui.ch = (int)sym; return K_CHAR;
            }
            int k = ui_map_key(ev.key.keysym.sym);
            if (k != K_NONE) return k;
        }
    }
    return K_NONE;
}

/* PipeWire of the emulator: the Flipper Emulator keeps the socket in /tmp when no login
 * session has one. Point the audio libraries at it if the app's own runtime has none. */
static void ui_find_pipewire(void) {
    const char *rt = getenv("XDG_RUNTIME_DIR");
    char p[512];
    if (getenv("PIPEWIRE_RUNTIME_DIR") || getenv("PIPEWIRE_REMOTE")) return;
    if (rt) { snprintf(p, sizeof p, "%s/pipewire-0", rt); if (access(p, F_OK) == 0) return; }
    const char *dirs[] = { "/run/user/1000", "/tmp", "/run/flipper-demo-audio", NULL };
    for (int i = 0; dirs[i]; i++) {
        snprintf(p, sizeof p, "%s/pipewire-0", dirs[i]);
        if (access(p, F_OK) == 0) { setenv("PIPEWIRE_RUNTIME_DIR", dirs[i], 1); return; }
    }
}

#endif
