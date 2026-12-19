/* PHKNZ DJ pocket -- Traktor Kontrol S2 MK1 over Linux hidraw, BOTH decks.
 * GPL-3.0-or-later. Included from mapping.c (uses its static helpers).
 *
 * One R36S plays deck A and deck B; the S2 is the controller AND the sound
 * card (class compliant: channels 1-2 master, 3-4 headphones).
 *
 * Report layout from Mixxx res/controllers/Traktor-Kontrol-S2-MK1-hid-scripts.js
 * (input offsets count the report ID as byte 0, as hidraw delivers it;
 * output offsets count from the first byte after the report ID).
 *
 * pad.conf switches (all optional):
 *   PHKNZ_S2_XFADER=1        use the crossfader (off: both decks full, like the Mac app)
 *   PHKNZ_S2_PITCH_INVERT=1  flip the pitch faders
 *   PHKNZ_S2_LED_SHIFT=0     LED byte offset if the lamps land one place off (default 1)
 *   PHKNZ_S2_LEDS=0          no lamps at all
 */
#ifdef __linux__
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

typedef struct {
    int btn, shift, sync, cue, play, pad[4];        /* report 1, transport byte */
    int loopb, in, out, reset, pfl;                  /* report 1, loop byte */
    int load, samples;                               /* report 1, byte 0x0B */
    int gpress, lpress, rpress;                      /* report 1, byte 0x0E */
    int fxb, fxbtn;                                  /* report 1: FX unit button 1 (HPF lock) */
    int jog;                                         /* report 1, 32-bit counter (low byte used) */
    int rate, vol, eq[3], fx1;                       /* report 2, 12-bit words */
    int encb;                                        /* report 2: left enc high nibble, gain low nibble */
    int rencb;                                       /* report 2: right enc low nibble */
    /* lamps (output report 0x80) */
    int l_play, l_cue, l_sync, l_shift, l_pad_g[4], l_pad_b[4], l_in, l_out, l_reset, l_pfl, l_samples, l_loaded, l_vu, l_peak, l_fx;
    int fx2, fx3, fxbtn2, fxbtn3, l_fx2, l_fx3;      /* FX knobs 2-3 (resonance, echo), FX buttons 2-3 (echo time, REC) */
} S2Side;

static const S2Side S2[2] = {
    { 0x0D,0x80,0x40,0x20,0x10,{0x08,0x04,0x02,0x01}, 0x09,0x40,0x20,0x10,0x80, 0x08,0x02, 0x01,0x02,0x04,
      0x09,0x04, 0x01, 0x0F,0x2B,{0x11,0x25,0x27},0x09, 0x01, 0x02,
      0x03,0x07,0x04,0x08,{0x0C,0x0B,0x0A,0x09},{0x10,0x0F,0x0E,0x0D},0x02,0x05,0x06,0x20,0x35,0x1F,0x15,0x01,0x1B,
      0x07,0x05,0x02,0x01,0x1A,0x19 },
    { 0x0C,0x80,0x40,0x20,0x10,{0x08,0x04,0x02,0x01}, 0x0B,0x40,0x20,0x10,0x80, 0x04,0x01, 0x10,0x20,0x40,
      0x0A,0x40, 0x05, 0x1F,0x2D,{0x21,0x23,0x29},0x19, 0x03, 0x04,
      0x23,0x27,0x24,0x28,{0x2C,0x2B,0x2A,0x29},{0x30,0x2F,0x2E,0x2D},0x22,0x21,0x26,0x1D,0x34,0x1E,0x11,0x25,0x38,
      0x17,0x15,0x20,0x10,0x37,0x36 },
};
enum { S2_BROWSE_PRESS = 0x08, S2_BROWSE = 0x02, S2_XFADER = 0x2F, S2_CUEMIX = 0x31, S2_OUT_LEN = 0x3E };

static int s2fd = -1, s2_writable;
static uint8_t s2r1[16], s2r2[52];
static int s2have1, s2have2;
static int s2_shift_held[2], s2_hot_down[2][4], s2_cue_down[2];
static int s2_jog_acc[2];
static int s2_pick[2][6];                            /* pickup: 0 vol, 1-3 eq, 4 pitch, 5 filter */
static int s2_audio_tried;
static uint8_t s2_led[S2_OUT_LEN + 1], s2_led_sent[S2_OUT_LEN + 1];
static Uint32 s2_led_at;
static int s2_xfader = -1, s2_pitch_inv, s2_led_shift = 1, s2_leds = 1;

void browser_key(int b);                             /* main.c */

static int s2_env(const char *k, int def) { const char *v = getenv(k); return v && *v ? atoi(v) : def; }
static int s2_word(const uint8_t *p, int i) { return p[i] | p[i + 1] << 8; }
static int s2_bit(const uint8_t *p, int off, int mask) { return !!(p[off] & mask); }
static int s2_edge(const uint8_t *now, const uint8_t *old, int off, int mask) {
    int a = s2_bit(now, off, mask), b = s2_bit(old, off, mask);
    return a == b ? 0 : a ? 1 : -1;
}
static int s2_nibble(int now, int old) { return ((now - old + 8) & 15) - 8; }   /* 4-bit relative encoder */
static float s2_norm(int raw) {                     /* 12-bit pot with a little dead band at the ends */
    float v = (raw - 40) / (4095.f - 80.f);
    return v < 0 ? 0 : v > 1 ? 1 : v;
}

static void s2_release_all(void) {
    for (int k = 0; k < 2; k++) {
        Deck *d = &g_eng.deck[k];
        for (int i = 0; i < 4; i++) if (s2_hot_down[k][i]) { s2_hot_down[k][i] = 0; deck_perform(d, ACT_HOT1 + i, 0); }
        if (s2_cue_down[k]) { s2_cue_down[k] = 0; deck_cue_up(d); }
        s2_shift_held[k] = 0;
    }
    s2have1 = s2have2 = 0;
    memset(s2_pick, 0, sizeof s2_pick);
    memset(s2_led_sent, 0xFF, sizeof s2_led_sent);
}

/* The S2 is the sound card too: put master on 1-2 and the headphones on 3-4. */
static void s2_audio_route(void) {
    if (s2_audio_tried) return;
    s2_audio_tried = 1;
    int n = SDL_GetNumAudioDevices(0);
    for (int i = 0; i < n; i++) {
        const char *nm = SDL_GetAudioDeviceName(i, 0);
        if (!nm) continue;
        if (!strcasestr(nm, "traktor") && !strcasestr(nm, "kontrol") && !strcasestr(nm, "S2")) continue;
        if (g_set.out_mode == OUT_QUAD && !strcmp(g_set.out_dev, nm) && g_eng.dev) return;
        od2_log("S2: audio -> %s (master 1-2, headphones 3-4)", nm);
        g_set.out_mode = OUT_QUAD;
        snprintf(g_set.out_dev, sizeof g_set.out_dev, "%s", nm);
        audio_apply_routing();
        if (g_eng.out_channels >= 4) ui_toast("S2: MASTER + HEADPHONES");
        else ui_toast("S2 audio: only %d channels", g_eng.out_channels);
        settings_save();
        return;
    }
    od2_log("S2: no S2 audio device among %d outputs -- keeping the current output", n);
    ui_toast("S2 CONNECTED  (no S2 sound card found)");
}

/* pickup: a pot only takes over once it reaches the value it would change */
static int s2_take(int k, int slot, float v, float target, float old) {
    if (s2_pick[k][slot]) return 1;
    if (fabsf(v - target) < .04f || (v - target) * (old - target) <= 0) { s2_pick[k][slot] = 1; return 1; }
    return 0;
}

static int s2_blocked(void) { return g_ui.settings || g_ed.open || g_bd.open || g_bd.move >= 0; }

static void s2_report1(const uint8_t *p) {
    if (!s2have1) { memcpy(s2r1, p, sizeof s2r1); s2have1 = 1; return; }
    const uint8_t *o = s2r1;
    int blocked = s2_blocked();
    for (int k = 0; k < 2; k++) {
        const S2Side *s = &S2[k];
        Deck *d = &g_eng.deck[k];
        int e;
        if ((e = s2_edge(p, o, s->btn, s->shift))) s2_shift_held[k] = e > 0;
        int sh = s2_shift_held[k];

        /* jog: nudge; with SHIFT, 0.01 BPM steps */
        int ticks = ((p[s->jog] - o[s->jog] + 128) & 255) - 128;
        if (ticks && abs(ticks) < 64 && !blocked) {
            if (sh) {
                s2_jog_acc[k] += ticks;
                while (abs(s2_jog_acc[k]) >= 6) {
                    int dir = s2_jog_acc[k] > 0 ? 1 : -1; s2_jog_acc[k] -= 6 * dir;
                    double bpm = deck_bpm(d);
                    if (d->track && d->track->bpm > 0 && bpm > 0 && !d->sync) {
                        double delta = ((round(bpm * 100) + dir) / 100 - bpm) / d->track->bpm;
                        if (fabs(d->tempo + delta) <= d->range + 1e-10) deck_tempo_nudge(d, delta);
                        ui_toast("%c  %.2f BPM", 'A' + k, deck_bpm(d));
                    }
                }
            } else action_value(k ? ACT_B_JOG64 : ACT_A_JOG64, 64 + (ticks > 63 ? 63 : ticks < -63 ? -63 : ticks));
        }

        /* buttons: a release always goes through, a press not while a menu is open */
        if ((e = s2_edge(p, o, s->btn, s->cue))) {
            if (e > 0 && !blocked) { s2_cue_down[k] = 1; deck_cue_down(d); }
            else if (e < 0 && s2_cue_down[k]) { s2_cue_down[k] = 0; deck_cue_up(d); }
        }
        for (int i = 0; i < 4; i++) if ((e = s2_edge(p, o, s->btn, s->pad[i]))) {
            if (e > 0 && !blocked) {
                if (sh) { d->last_hot = 4 * g_ui.bank + i; deck_perform(d, ACT_HOT_CLEAR, 1); }
                else { s2_hot_down[k][i] = 1; deck_hot(d, 4 * g_ui.bank + i); }
            } else if (e < 0 && s2_hot_down[k][i]) { s2_hot_down[k][i] = 0; deck_perform(d, ACT_HOT1 + i, 0); }
        }
        if (blocked) continue;
        if (s2_edge(p, o, s->btn, s->play) > 0) deck_play(d);
        if (s2_edge(p, o, s->btn, s->sync) > 0) { if (sh) deck_keylock_toggle(d); else deck_sync_toggle(d); }
        if (s2_edge(p, o, s->loopb, s->in) > 0) deck_perform(d, ACT_LOOP_IN, 1);
        if (s2_edge(p, o, s->loopb, s->out) > 0) deck_perform(d, ACT_LOOP_OUT, 1);
        if (s2_edge(p, o, s->loopb, s->reset) > 0) { deck_tempo_reset(d); ui_toast("%c  TEMPO 0", 'A' + k); }
        if (s2_edge(p, o, s->loopb, s->pfl) > 0) pfl_toggle(k);
        if (s2_edge(p, o, 0x0B, s->samples) > 0) eq_kill(k, 2);
        if (s2_edge(p, o, s->fxb, s->fxbtn) > 0) deck_hpf_toggle(d);
        if (s2_edge(p, o, s->fxb, s->fxbtn2) > 0) {                       /* echo time: 3/4 -> 1/2 -> 1 -> 1/4 beat */
            static const float divs[4] = { .75f, .5f, 1.f, .25f }; static const char *nm[4] = { "3/4", "1/2", "1", "1/4" };
            int i = 0; while (i < 4 && fabsf(divs[i] - d->fx[2].knob_div) > .01f) i++;
            i = (i + 1) % 4; d->fx[2].knob_div = divs[i]; ui_toast("%c  ECHO %s BEAT", 'A' + k, nm[i]);
        }
        if (s2_edge(p, o, s->fxb, s->fxbtn3) > 0) {                       /* REC: press starts, SHIFT + press stops */
            if (!rec_active()) rec_start(); else if (sh) rec_stop(); else ui_toast("REC %s  --  SHIFT + REC STOPPAR", rec_clock());
        }
        if (s2_edge(p, o, 0x0E, s->gpress) > 0) gain_step(k, 0);
        if (s2_edge(p, o, 0x0E, s->rpress) > 0) { if (sh) deck_reloop(d); else deck_loop_toggle(d); }
        if (s2_edge(p, o, 0x0E, s->lpress) > 0) action_down(ACT_QUANTIZE);
        if (s2_edge(p, o, 0x0B, s->load) > 0) { if (sh) browser_match_toggle(); else mix_load(k); }
    }
    if (s2_edge(p, o, 0x0E, S2_BROWSE_PRESS) > 0 && !s2_blocked()) {
        if (!g_ui.browser) g_ui.browser = 1;
        else if (s2_shift_held[0] || s2_shift_held[1]) browser_key(B_LEFT);              /* up a folder */
        else if (g_lib.n > 0 && g_lib.e[g_ui.sel].kind != LIB_TRACK) browser_key(B_RIGHT);
        else g_ui.browser = 0;
    }
    memcpy(s2r1, p, sizeof s2r1);
}

static void s2_report2(const uint8_t *p) {
    if (!s2have2) { memcpy(s2r2, p, sizeof s2r2); s2have2 = 1; return; }
    const uint8_t *o = s2r2;
    if (s2_blocked()) { memcpy(s2r2, p, sizeof s2r2); return; }
    for (int k = 0; k < 2; k++) {
        const S2Side *s = &S2[k];
        Deck *d = &g_eng.deck[k];
        int sh = s2_shift_held[k];
        /* encoders */
        int le = s2_nibble(p[s->encb] >> 4, o[s->encb] >> 4);
        if (le && abs(le) <= 4) {
            if (sh) { g_set.jump_beats = fminf(64, fmaxf(1, g_set.jump_beats * (le > 0 ? 2.f : .5f))); ui_toast("JUMP %g BEATS", g_set.jump_beats); }
            else deck_beat_jump(d, le * (g_set.jump_beats > 0 ? g_set.jump_beats : 4));
        }
        int ge = s2_nibble(p[s->encb] & 15, o[s->encb] & 15);
        if (ge && abs(ge) <= 4) { deck_trim(d, fmaxf(-12, fminf(12, d->trim_db + .5f * ge))); ui_toast("%c  GAIN %+.1f dB", 'A' + k, d->trim_db); }
        int re = s2_nibble(p[s->rencb] & 15, o[s->rencb] & 15);
        if (re && abs(re) <= 4) for (int j = 0; j < abs(re); j++) deck_loop_scale(d, re > 0 ? 2.f : .5f);

        /* pots */
        for (int j = 0; j < 2; j++) {                                    /* FX knob 2 = resonance, 3 = echo */
            int off = j ? s->fx3 : s->fx2, raw = s2_word(p, off);
            if (raw > 4095 || abs(raw - s2_word(o, off)) < 12) continue;
            float v = s2_norm(raw);
            if (j) d->fx_echo = v < .03f ? 0 : v; else d->fx_reso = v < .03f ? 0 : v;
        }
        int offs[6] = { s->vol, s->eq[0], s->eq[1], s->eq[2], s->rate, s->fx1 };
        for (int i = 0; i < 6; i++) {
            int raw = s2_word(p, offs[i]), old = s2_word(o, offs[i]);
            if (raw > 4095 || abs(raw - old) < 12) continue;
            float v = s2_norm(raw), ov = s2_norm(old);
            if (i == 4 && s2_pitch_inv) { v = 1 - v; ov = 1 - ov; }
            float target = i == 0 ? d->volume : i < 4 ? d->eq[i - 1]
                         : i == 4 ? (d->range > 0 ? .5f + .5f * (float)(d->tempo / d->range) : .5f)
                         : .5f + .5f * g_midi_fx[k];
            if (!s2_take(k, i, v, target, ov)) {
                if (i != 5) ui_toast("%c  PICKUP %s", 'A' + k, i == 0 ? "VOLUME" : i == 4 ? "PITCH" : i == 1 ? "HI" : i == 2 ? "MID" : "LOW");
                memcpy((uint8_t *)o + offs[i], p + offs[i], 2);
                continue;
            }
            if (i == 0) d->volume = v;
            else if (i < 4) d->eq[i - 1] = fabsf(v - .5f) < .02f ? .5f : v;          /* centre = 0 dB */
            else if (i == 4) { if (!d->sync && d->track) deck_tempo_nudge(d, (fabsf(v - .5f) < .006f ? 0 : (2 * v - 1) * d->range) - d->tempo); }
            else { float f = 2 * v - 1; g_midi_fx[k] = fabsf(f) < .04f ? 0 : f; }     /* FX knob 1 = filter, centre off */
        }
    }
    int b = s2_nibble(p[S2_BROWSE] >> 4, o[S2_BROWSE] >> 4);
    if (b && abs(b) <= 4) {
        if (!g_ui.browser) g_ui.browser = 1;
        else for (int j = 0; j < abs(b) * ((s2_shift_held[0] || s2_shift_held[1]) ? 5 : 1); j++) browser_key(b > 0 ? B_DOWN : B_UP);
    }
    int cm = s2_word(p, S2_CUEMIX);
    if (cm <= 4095 && abs(cm - s2_word(o, S2_CUEMIX)) >= 12) action_value(ACT_CUE_MIX, (int)lroundf(s2_norm(cm) * 127));
    int xf = s2_word(p, S2_XFADER);
    if (s2_xfader && xf <= 4095 && abs(xf - s2_word(o, S2_XFADER)) >= 12) g_eng.xfade = s2_norm(xf);
    memcpy(s2r2, p, sizeof s2r2);
}

static void s2_led_set(int off, int on) { if (off + s2_led_shift <= S2_OUT_LEN) s2_led[off + s2_led_shift] = on ? 0x1F : 0; }
static void s2_led_dim(int off, int lvl) { if (off + s2_led_shift <= S2_OUT_LEN) s2_led[off + s2_led_shift] = (uint8_t)lvl; }

static void s2_lamps(void) {
    if (!s2_writable || !s2_leds) return;
    Uint32 now = SDL_GetTicks();
    if (now - s2_led_at < 33) return;
    s2_led_at = now;
    int blink = (now / 400) & 1;
    memset(s2_led, 0, sizeof s2_led);
    s2_led[0] = 0x80;
    for (int k = 0; k < 2; k++) {
        const S2Side *s = &S2[k];
        Deck *d = &g_eng.deck[k];
        int loaded = d->track != NULL;
        s2_led_set(s->l_play, d->playing || (loaded && d->play_wait) || (loaded && !d->playing && blink));
        s2_led_set(s->l_cue, loaded && (d->cue_preview || !d->playing));
        s2_led_set(s->l_sync, d->sync);
        s2_led_set(s->l_shift, s2_shift_held[k]);
        for (int i = 0; i < 4; i++) {
            int set = loaded && (d->cues.mask >> (4 * g_ui.bank + i) & 1);
            s2_led_set(s->l_pad_b[i], set);
            s2_led_dim(s->l_pad_g[i], set ? 0 : 0x04);
        }
        s2_led_set(s->l_in, d->loop_on);
        s2_led_set(s->l_out, d->loop_on);
        s2_led_dim(s->l_reset, fabs(d->tempo) < 1e-9 ? 0x04 : 0x1F);
        s2_led_set(s->l_pfl, g_eng.pfl[k]);
        s2_led_set(s->l_samples, d->eq_kill[2]);
        s2_led_set(s->l_loaded, loaded);
        s2_led_set(s->l_fx, d->hpf_lock);
        s2_led_set(s->l_fx2, d->fx_echo > 0);
        s2_led_set(s->l_fx3, rec_active() && blink);
        float vu = g_ui.vu[k] * (d->volume > 0 ? 1 : 0);
        for (int i = 0; i < 4; i++) s2_led_set(s->l_vu + i, vu > (i + 1) * .2f);
        s2_led_set(s->l_peak, vu > .98f);
    }
    if (!memcmp(s2_led, s2_led_sent, sizeof s2_led)) return;
    if (write(s2fd, s2_led, sizeof s2_led) == (ssize_t)sizeof s2_led) memcpy(s2_led_sent, s2_led, sizeof s2_led);
    else { od2_log("S2: LED write failed (%s) -- lamps off", strerror(errno)); s2_writable = 0; }
}

static void s2_event(const uint8_t *p, int n) {
    if (n < 1) return;
    if (g_ui.settings && g_ui.sub == 9) {               /* USB & audio test page: show what arrives */
        usb_diag.at[1] = SDL_GetTicks();
        snprintf(usb_diag.last[1], 144, "S2 report %02X  %d bytes   #%u", p[0], n, ++usb_diag.events[1]);
        return;
    }
    if (p[0] == 1 && n >= 15) s2_report1(p);
    else if (p[0] == 2 && n >= 51) s2_report2(p);
}

int mapping_s2_status(void) { return s2fd < 0 ? 0 : (g_eng.out_mode == OUT_QUAD && g_eng.out_channels >= 4) ? 2 : 1; }

/* test hook (OD2_SCRIPT "s2=01 00 ...") */
void mapping_s2_inject(const uint8_t *p, int n) {
    if (s2_xfader < 0) { s2_xfader = s2_env("PHKNZ_S2_XFADER", 0); s2_pitch_inv = s2_env("PHKNZ_S2_PITCH_INVERT", 0); }
    s2_event(p, n);
    const char *dump = getenv("OD2_S2_LEDDUMP");     /* tests: write the lamp reports to a file */
    if (dump && *dump) {
        if (s2fd < 0) { s2fd = open(dump, O_WRONLY | O_CREAT | O_TRUNC, 0644); s2_writable = s2fd >= 0; }
        s2_led_at = 0; s2_lamps();
    }
}

static int s2_poll(void) {
    static double retry;
    if (getenv("OD2_S2_LEDDUMP")) return 0;
    if (s2_xfader < 0) {
        s2_xfader = s2_env("PHKNZ_S2_XFADER", 0);
        s2_pitch_inv = s2_env("PHKNZ_S2_PITCH_INVERT", 0);
        s2_led_shift = s2_env("PHKNZ_S2_LED_SHIFT", 1) ? 1 : 0;
        s2_leds = s2_env("PHKNZ_S2_LEDS", 1);
    }
    if (s2fd < 0) {
        if (now_seconds() < retry) return 0;
        retry = now_seconds() + 1;
        snprintf(hid_problem, sizeof hid_problem, "Ingen S2 (hidraw)");
        for (int i = 0; i < 32; i++) {
            char path[128], line[256];
            snprintf(path, sizeof path, "/sys/class/hidraw/hidraw%d/device/uevent", i);
            FILE *f = fopen(path, "r"); if (!f) continue;
            unsigned bus, v, pr; int found = 0;
            while (fgets(line, sizeof line, f))
                if (sscanf(line, "HID_ID=%x:%x:%x", &bus, &v, &pr) == 3 && bus == 3 && v == 0x17cc && pr == 0x1101) found = 1;
            fclose(f); if (!found) continue;
            snprintf(path, sizeof path, "/dev/hidraw%d", i);
            s2fd = open(path, O_RDWR | O_NONBLOCK | O_CLOEXEC); s2_writable = s2fd >= 0;
            if (s2fd < 0) s2fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
            if (s2fd >= 0) {
                s2_release_all();
                od2_log("S2 MK1: %s (%s)", path, s2_writable ? "lamps on" : "read only, no lamps");
                snprintf(hid_problem, sizeof hid_problem, "S2 HID öppen %s", path);
                if (!s2_xfader) { g_eng.xcurve = g_set.xcurve = 2; g_eng.xfade = .5f; }   /* both decks full */
                s2_audio_tried = 0; s2_audio_route();
                break;
            }
            snprintf(hid_problem, sizeof hid_problem, "S2: %s", strerror(errno));
            if (errno == EACCES) od2_log("S2: no permission on %s (the launcher should chmod it)", path);
        }
        if (s2fd < 0) return 0;
    }
    int events = 0;
    for (int i = 0; s2fd >= 0 && i < 64; i++) {
        uint8_t buf[128]; int n = read(s2fd, buf, sizeof buf);
        if (n < 0 && (errno == EAGAIN || errno == EINTR)) break;
        if (n <= 0) { close(s2fd); s2fd = -1; s2_release_all(); ui_toast("S2 DISCONNECTED"); od2_log("S2: gone"); break; }
        s2_event(buf, n); events++;
    }
    if (s2fd >= 0) s2_lamps();
    return events;
}
#else
static int s2_poll(void) { return 0; }
int mapping_s2_status(void) { return 0; }
void mapping_s2_inject(const uint8_t *p, int n) { (void)p; (void)n; }
#endif
