/* Device icons for the Flipper One panel, drawn from lines and shapes so they scale:
 * the base size is 24x24 pixels, s = 1 or 2. SPDX-License-Identifier: MIT */
#ifndef FE_ICONS_H
#define FE_ICONS_H
#include "ui.h"

enum { IC_BT = 0, IC_KEYBOARD, IC_MOUSE, IC_HEADPHONES, IC_SPEAKER, IC_TV, IC_PHONE, IC_COMPUTER,
       IC_GAMEPAD, IC_WATCH, IC_SCAN, IC_PRINTER, IC_CAMERA, IC_COUNT };

static const char *icon_name(int k) {
    static const char *n[] = { "Bluetooth device", "Keyboard", "Mouse", "Headphones", "Speaker", "TV / display",
                               "Phone", "Computer", "Game controller", "Watch", "Search", "Printer", "Camera" };
    return k >= 0 && k < IC_COUNT ? n[k] : n[0];
}

/* the drawing helpers work in a 24x24 grid; S scales, X/Y place */
#define IX(v) (x + (v) * s)
#define IY(v) (y + (v) * s)
static void ic_fill(int x, int y, int s, int x0, int y0, int w, int h, uint8_t c) { ui_fill(IX(x0), IY(y0), w * s, h * s, c); }
static void ic_rect(int x, int y, int s, int x0, int y0, int w, int h, uint8_t c) {
    ic_fill(x, y, s, x0, y0, w, 1, c); ic_fill(x, y, s, x0, y0 + h - 1, w, 1, c);
    ic_fill(x, y, s, x0, y0, 1, h, c); ic_fill(x, y, s, x0 + w - 1, y0, 1, h, c);
}
static void ic_line(int x, int y, int s, int x0, int y0, int x1, int y1, uint8_t c) {
    for (int a = 0; a < s; a++) for (int b = 0; b < s; b++) ui_line(IX(x0) + a, IY(y0) + b, IX(x1) + a, IY(y1) + b, c);
}
static void ic_circle(int x, int y, int s, int cx, int cy, int r, uint8_t c, int fill) {
    if (fill) { ui_circle(IX(cx) + s / 2, IY(cy) + s / 2, r * s, c, 1); return; }
    for (int t = 0; t < s; t++) ui_circle(IX(cx) + s / 2, IY(cy) + s / 2, r * s - t, c, 0);
}

static void draw_icon(int k, int x, int y, int s, uint8_t fg, uint8_t bg) {
    switch (k) {
    case IC_KEYBOARD:
        ic_rect(x, y, s, 1, 6, 22, 13, fg);
        for (int r = 0; r < 2; r++) for (int i = 0; i < 6; i++) ic_fill(x, y, s, 4 + i * 3, 9 + r * 3, 2, 2, fg);
        ic_fill(x, y, s, 7, 15, 10, 2, fg);
        break;
    case IC_MOUSE:
        ic_rect(x, y, s, 7, 3, 10, 18, fg);
        ic_fill(x, y, s, 7, 3, 1, 1, bg); ic_fill(x, y, s, 16, 3, 1, 1, bg); ic_fill(x, y, s, 7, 20, 1, 1, bg); ic_fill(x, y, s, 16, 20, 1, 1, bg);
        ic_fill(x, y, s, 8, 4, 1, 1, fg); ic_fill(x, y, s, 15, 4, 1, 1, fg); ic_fill(x, y, s, 8, 19, 1, 1, fg); ic_fill(x, y, s, 15, 19, 1, 1, fg);
        ic_fill(x, y, s, 7, 10, 10, 1, fg); ic_fill(x, y, s, 12, 3, 1, 7, fg);
        ic_fill(x, y, s, 11, 5, 3, 3, fg);
        break;
    case IC_HEADPHONES:
        ic_circle(x, y, s, 12, 13, 9, fg, 0);
        ic_fill(x, y, s, 2, 13, 21, 10, bg);
        ic_fill(x, y, s, 2, 13, 4, 8, fg); ic_fill(x, y, s, 18, 13, 4, 8, fg);
        ic_fill(x, y, s, 3, 12, 1, 1, fg); ic_fill(x, y, s, 20, 12, 1, 1, fg);
        break;
    case IC_SPEAKER:
        ic_rect(x, y, s, 6, 1, 12, 22, fg);
        ic_circle(x, y, s, 12, 6, 2, fg, 0);
        ic_circle(x, y, s, 12, 15, 5, fg, 0);
        ic_circle(x, y, s, 12, 15, 1, fg, 1);
        break;
    case IC_TV:
        ic_rect(x, y, s, 1, 3, 22, 15, fg);
        ic_rect(x, y, s, 3, 5, 18, 11, fg);
        ic_fill(x, y, s, 11, 18, 2, 2, fg);
        ic_fill(x, y, s, 6, 20, 12, 2, fg);
        break;
    case IC_PHONE:
        ic_rect(x, y, s, 6, 1, 12, 22, fg);
        ic_rect(x, y, s, 8, 4, 8, 13, fg);
        ic_fill(x, y, s, 10, 2, 4, 1, fg);
        ic_fill(x, y, s, 11, 19, 2, 2, fg);
        break;
    case IC_COMPUTER:
        ic_rect(x, y, s, 3, 3, 18, 13, fg);
        ic_rect(x, y, s, 5, 5, 14, 9, fg);
        ic_fill(x, y, s, 1, 17, 22, 2, fg);
        ic_fill(x, y, s, 2, 19, 20, 1, fg);
        ic_fill(x, y, s, 10, 17, 4, 1, bg);
        break;
    case IC_GAMEPAD:
        ic_circle(x, y, s, 6, 13, 5, fg, 1);
        ic_circle(x, y, s, 17, 13, 5, fg, 1);
        ic_fill(x, y, s, 6, 8, 12, 10, fg);
        ic_fill(x, y, s, 5, 11, 3, 1, bg); ic_fill(x, y, s, 6, 10, 1, 3, bg);
        ic_fill(x, y, s, 16, 10, 2, 2, bg); ic_fill(x, y, s, 19, 13, 2, 2, bg);
        ic_fill(x, y, s, 10, 11, 1, 1, bg); ic_fill(x, y, s, 13, 11, 1, 1, bg);
        break;
    case IC_WATCH:
        ic_fill(x, y, s, 8, 0, 8, 5, fg); ic_fill(x, y, s, 8, 19, 8, 5, fg);
        ic_circle(x, y, s, 12, 12, 8, fg, 1);
        ic_circle(x, y, s, 12, 12, 6, bg, 1);
        ic_fill(x, y, s, 12, 7, 1, 6, fg); ic_fill(x, y, s, 12, 12, 4, 1, fg);
        break;
    case IC_SCAN:
        ic_circle(x, y, s, 10, 10, 7, fg, 0);
        ic_circle(x, y, s, 10, 10, 6, fg, 0);
        ic_line(x, y, s, 15, 15, 21, 21, fg); ic_line(x, y, s, 16, 15, 22, 21, fg); ic_line(x, y, s, 15, 16, 21, 22, fg);
        break;
    case IC_PRINTER:
        ic_rect(x, y, s, 6, 2, 12, 6, fg);
        ic_rect(x, y, s, 2, 8, 20, 10, fg);
        ic_fill(x, y, s, 6, 15, 12, 7, bg); ic_rect(x, y, s, 6, 15, 12, 7, fg);
        ic_fill(x, y, s, 18, 10, 2, 2, fg);
        break;
    case IC_CAMERA:
        ic_rect(x, y, s, 1, 6, 22, 15, fg);
        ic_fill(x, y, s, 7, 3, 10, 3, fg);
        ic_circle(x, y, s, 12, 13, 5, fg, 0);
        ic_circle(x, y, s, 12, 13, 2, fg, 1);
        break;
    default: /* Bluetooth rune */
        ic_line(x, y, s, 12, 2, 12, 21, fg);
        ic_line(x, y, s, 12, 2, 17, 7, fg); ic_line(x, y, s, 17, 7, 7, 16, fg);
        ic_line(x, y, s, 12, 21, 17, 16, fg); ic_line(x, y, s, 17, 16, 7, 7, fg);
        break;
    }
}
#undef IX
#undef IY

/* signal strength as 4 bars (rssi in dBm) */
static void draw_signal(int x, int y, int rssi, uint8_t fg) {
    int n = rssi >= -60 ? 4 : rssi >= -70 ? 3 : rssi >= -80 ? 2 : 1;
    for (int i = 0; i < 4; i++) {
        int h = 2 + i * 2;
        if (i < n) ui_fill(x + i * 3, y + 8 - h, 2, h, fg);
        else ui_fill(x + i * 3, y + 7, 2, 1, fg);
    }
}
#endif
