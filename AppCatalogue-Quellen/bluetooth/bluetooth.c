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
#include "ui.h"

#define VERSION "1.0"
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

static const char *kind(const Dev *d) {
    if (strstr(d->icon, "audio") || strstr(d->icon, "headset") || strstr(d->icon, "headphone")) return "audio";
    if (strstr(d->icon, "keyboard")) return "keyboard";
    if (strstr(d->icon, "mouse")) return "mouse";
    if (strstr(d->icon, "phone")) return "phone";
    if (strstr(d->icon, "computer")) return "computer";
    if (strstr(d->icon, "gaming") || strstr(d->icon, "joystick")) return "gamepad";
    return "";
}

static const char *spinner(void) {
    static const char *s[] = { "-", "\\", "|", "/" };
    return s[(pSDL_GetTicks() / 200) % 4];
}

/* ---- screens --------------------------------------------------------------------------- */
static void device_screen(const char *mac) {
    int sel = 0;
    for (;;) {
        Dev d; int found = 0;
        pthread_mutex_lock(&lock);
        for (int i = 0; i < ndev; i++) if (!strcmp(devs[i].mac, mac)) { d = devs[i]; found = 1; }
        pthread_mutex_unlock(&lock);
        if (!found) { memset(&d, 0, sizeof d); snprintf(d.mac, sizeof d.mac, "%s", mac); snprintf(d.name, sizeof d.name, "%s", mac); }
        const char *acts[4]; int ids[4]; int na = 0;
        if (!d.paired) { acts[na] = "Pair and connect"; ids[na++] = JOB_PAIR; }
        else if (!d.connected) { acts[na] = "Connect"; ids[na++] = JOB_CONNECT; }
        else { acts[na] = "Disconnect"; ids[na++] = JOB_DISCONNECT; }
        if (d.paired || found) { acts[na] = "Forget"; ids[na++] = JOB_FORGET; }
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
                while (working()) { ui_clear(255); ui_header("Bluetooth", NULL); ui_textf(4, 60, 0, "Forgetting ... %s", spinner()); ui_present(); pSDL_Delay(50); }
                return;
            }
        }

        ui_clear(255);
        ui_header(d.name, NULL);
        ui_textf(4, 16, 0, "%s", d.mac);
        int y = 28;
        char st[120];
        snprintf(st, sizeof st, "%s%s%s%s", d.connected ? "Connected" : d.paired ? "Paired, not connected" : "Not paired",
                 kind(&d)[0] ? " - " : "", kind(&d), "");
        ui_text(4, y, st, 0, UI_W - 8); y += 11;
        if (d.have_rssi) { ui_textf(4, y, 0, "Signal %d dBm", d.rssi); y += 11; }
        y += 3;
        for (int i = 0; i < na; i++) {
            if (i == sel) { ui_fill(0, y - 1, UI_W, 11, 0); ui_text(8, y, acts[i], 255, 0); }
            else ui_text(8, y, acts[i], 0, 0);
            y += 12;
        }
        if (working() && job != JOB_SCAN && job != JOB_REFRESH) { ui_fill(0, UI_H - 24, UI_W, 12, 230); ui_textf(4, UI_H - 23, 0, "Working ... %s (up to 40 s)", spinner()); }
        else if (pending_job != JOB_NONE) { ui_fill(0, UI_H - 24, UI_W, 12, 230); ui_textf(4, UI_H - 23, 0, "Waiting for the scan ... %s", spinner()); }
        else if (job_msg[0]) { ui_fill(0, UI_H - 24, UI_W, 12, 230); ui_text(4, UI_H - 23, job_msg, 0, UI_W - 8); }
        ui_footer("Ok: do it   Back: devices");
        ui_present();
        pSDL_Delay(40);
    }
}

int main(void) {
    if (ui_open("Bluetooth") != 0) return 1;
    ui_log("bluetooth %s started", VERSION);
    pthread_t th;
    pthread_create(&th, NULL, worker, NULL);
    start_job(JOB_REFRESH, NULL);
    int sel = 0, top = 0;
    unsigned last_refresh = pSDL_GetTicks();
    const int ROW = 11, Y0 = 15, ROWS = (UI_H - Y0 - 24) / ROW;
    for (;;) {
        int k = ui_key();
        if (k == K_QUIT || k == K_CLOSE || k == K_BACK) break;
        pthread_mutex_lock(&lock);
        int n = ndev + 1;    /* row 0: scan */
        if (k == K_UP && sel > 0) sel--;
        if (k == K_DOWN && sel < n - 1) sel++;
        if (sel >= n) sel = n - 1;
        char mac[18] = "";
        if (sel > 0) snprintf(mac, sizeof mac, "%s", devs[sel - 1].mac);
        pthread_mutex_unlock(&lock);
        if (k == K_OK) {
            if (sel == 0) { if (adapter_ok) start_job(JOB_SCAN, NULL); else start_job(JOB_REFRESH, NULL); }
            else { job_msg[0] = 0; device_screen(mac); }
        }
        if (!working() && pSDL_GetTicks() - last_refresh > 6000) {
            last_refresh = pSDL_GetTicks();
            start_job(JOB_REFRESH, NULL);
        }
        if (sel < top) top = sel;
        if (sel >= top + ROWS) top = sel - ROWS + 1;

        ui_clear(255);
        ui_header("Bluetooth", adapter_ok ? (powered ? "on" : "off") : "");
        pthread_mutex_lock(&lock);
        for (int i = top; i < ndev + 1 && i < top + ROWS; i++) {
            int y = Y0 + (i - top) * ROW;
            char row[96];
            if (i == 0) {
                if (scan_left > 0) snprintf(row, sizeof row, "Scanning ... %s %d s", spinner(), scan_left);
                else snprintf(row, sizeof row, adapter_ok ? "> Scan for devices" : "> Check again");
            } else {
                Dev *d = &devs[i - 1];
                snprintf(row, sizeof row, "%s %s", d->connected ? "[*]" : d->paired ? "[+]" : "   ", d->name);
            }
            uint8_t fg = 0;
            if (i == sel) { ui_fill(0, y - 1, UI_W, ROW, 0); fg = 255; }
            ui_text(4, y, row, fg, UI_W - 8);
        }
        pthread_mutex_unlock(&lock);
        const char *msg = adapter_msg[0] ? adapter_msg : job_msg[0] ? job_msg : (ndev ? "[*] connected  [+] paired" : "No devices yet: Ok on Scan.");
        if (!adapter_ok && adapter_msg[0]) {
            ui_fill(0, 28, UI_W, UI_H - 40, 255);
            ui_wrap(4, 32, UI_W - 8, adapter_msg, 0);
        } else {
            ui_fill(0, UI_H - 23, UI_W, 11, 230);
            ui_text(3, UI_H - 22, msg, 0, UI_W - 6);
        }
        ui_footer(working() && scan_left == 0 && job != JOB_REFRESH ? "Working ..." : "Ok: open   Back: close");
        ui_present();
        pSDL_Delay(40);
    }
    ui_close();
    return 0;
}
