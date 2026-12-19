/* PHKNZ DJ pocket -- record the set. GPL-3.0-or-later.
 *
 * The audio thread copies the master (what the crowd hears) into a lock-free
 * ring; a low-priority thread writes it to data/recordings/PHKNZ-<date>.wav
 * as 16-bit stereo. The WAV header is fixed up every few seconds, so a crash
 * or a dead battery still leaves a playable file. A new file starts before
 * the FAT32 4 GB limit (about 6 hours at 48 kHz). */
#include "od2.h"
#include "plat.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define RING (1 << 18)                    /* frames: ~5 s at 48 kHz */
#define SPLIT_BYTES 3500000000u

static int16_t ring[RING * 2];
static _Atomic uint32_t r_w, r_r;          /* frames written / read, wrap freely */
static _Atomic int on, dropped;
static SDL_Thread *thr;
static char dir[1024], cur[1200];
static Uint32 started_ms;
static int rec_rate;

void rec_init(const char *data_dir) { snprintf(dir, sizeof dir, "%s/recordings", data_dir); }
int rec_active(void) { return atomic_load(&on); }

const char *rec_clock(void) {
    static char b[16];
    Uint32 s = atomic_load(&on) ? (SDL_GetTicks() - started_ms) / 1000 : 0;
    if (s >= 3600) snprintf(b, sizeof b, "%u:%02u:%02u", s / 3600, s / 60 % 60, s % 60);
    else snprintf(b, sizeof b, "%02u:%02u", s / 60, s % 60);
    return b;
}

/* audio thread: never blocks, drops when the card can't keep up */
void rec_push(const float *st, int frames) {
    if (!atomic_load_explicit(&on, memory_order_relaxed)) return;
    uint32_t w = atomic_load_explicit(&r_w, memory_order_relaxed), r = atomic_load_explicit(&r_r, memory_order_acquire);
    if ((uint32_t)(w - r) + (uint32_t)frames > RING) { atomic_fetch_add(&dropped, frames); return; }
    for (int i = 0; i < frames; i++) {
        uint32_t p = (w + i) & (RING - 1);
        for (int c = 0; c < 2; c++) {
            float v = st[2 * i + c] * 32767.f;
            ring[2 * p + c] = (int16_t)(v > 32767.f ? 32767 : v < -32768.f ? -32768 : v);
        }
    }
    atomic_store_explicit(&r_w, w + frames, memory_order_release);
}

static void put32(uint8_t *p, uint32_t v) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }
static void header(FILE *f, uint32_t data) {
    uint8_t h[44] = { 'R','I','F','F',0,0,0,0,'W','A','V','E','f','m','t',' ',16,0,0,0,1,0,2,0 };
    put32(h + 4, 36 + data); put32(h + 24, rec_rate); put32(h + 28, rec_rate * 4);
    h[32] = 4; h[34] = 16; memcpy(h + 36, "data", 4); put32(h + 40, data);
    long at = ftell(f); fseek(f, 0, SEEK_SET); fwrite(h, 1, 44, f); fseek(f, at > 44 ? at : 44, SEEK_SET);
}

static FILE *open_new(int part) {
    plat_mkdir(dir);
    time_t t = time(NULL); struct tm tm; localtime_r(&t, &tm);
    char stamp[32]; strftime(stamp, sizeof stamp, "%Y-%m-%d_%H%M", &tm);
    if (part) snprintf(cur, sizeof cur, "%s/PHKNZ-%s_del%d.wav", dir, stamp, part + 1);
    else snprintf(cur, sizeof cur, "%s/PHKNZ-%s.wav", dir, stamp);
    FILE *f = fopen(cur, "wb");
    if (f) header(f, 0);
    return f;
}

static int writer(void *u) {
    (void)u;
    plat_lower_thread(10);
    int part = 0; uint32_t bytes = 0; Uint32 fixed = SDL_GetTicks();
    FILE *f = open_new(part);
    if (!f) { od2_log("rec: cannot write %s", cur); atomic_store(&on, 0); ui_toast("REC: KAN INTE SKRIVA PÅ KORTET"); return 0; }
    od2_log("rec: %s", cur);
    for (;;) {
        uint32_t w = atomic_load_explicit(&r_w, memory_order_acquire), r = atomic_load_explicit(&r_r, memory_order_relaxed);
        uint32_t n = w - r;
        if (!n) {
            if (!atomic_load(&on)) break;
            SDL_Delay(20); continue;
        }
        uint32_t p = r & (RING - 1), run = n < RING - p ? n : RING - p;
        if (fwrite(ring + 2 * p, 4, run, f) != run) { od2_log("rec: write failed (card full?)"); ui_toast("REC STOPPAD: KORTET FULLT?"); atomic_store(&on, 0); }
        bytes += run * 4;
        atomic_store_explicit(&r_r, r + run, memory_order_release);
        if (SDL_GetTicks() - fixed > 5000) { fixed = SDL_GetTicks(); header(f, bytes); fflush(f); }
        if (bytes > SPLIT_BYTES) { header(f, bytes); fclose(f); bytes = 0; f = open_new(++part); if (!f) { atomic_store(&on, 0); break; } }
    }
    if (f) { header(f, bytes); fclose(f); }
    int d = atomic_exchange(&dropped, 0);
    od2_log("rec: closed %s (%u MB%s)", cur, bytes >> 20, d ? ", some audio dropped" : "");
    return 0;
}

void rec_start(void) {
    if (atomic_load(&on) || !dir[0]) return;
    if (thr) { SDL_WaitThread(thr, NULL); thr = NULL; }
    rec_rate = g_eng.rate > 0 ? g_eng.rate : 48000;
    atomic_store(&r_w, 0); atomic_store(&r_r, 0); atomic_store(&dropped, 0);
    started_ms = SDL_GetTicks();
    atomic_store(&on, 1);
    thr = SDL_CreateThread(writer, "phknz-rec", NULL);
    if (!thr) { atomic_store(&on, 0); ui_toast("REC: KUNDE INTE STARTA"); return; }
    ui_toast("● REC  --  spelar in setet");
}

void rec_stop(void) {
    if (!atomic_load(&on)) return;
    char clock[16]; snprintf(clock, sizeof clock, "%s", rec_clock());
    atomic_store(&on, 0);
    if (thr) { SDL_WaitThread(thr, NULL); thr = NULL; }
    const char *name = strrchr(cur, '/');
    ui_toast("REC SPARAD  %s  %s", clock, name ? name + 1 : cur);
}
