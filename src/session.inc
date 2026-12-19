/* PHKNZ DJ pocket -- crash guard. GPL-3.0-or-later. Included from main.c.
 *
 * Once a second the two decks are written to data/session.txt (track, place,
 * tempo, faders). A normal quit deletes the file. If the app died instead,
 * the launcher starts it again and session_restore() reloads the tracks; a
 * deck that was playing comes back where the music would be by now. */
#include <time.h>

typedef struct {
    int active, playing, sync, keylock;
    double secs, tempo, saved_at;
    float volume, eq[3], trim;
    Uint32 started;
} Resume;
static Resume g_resume[2];
static char g_session_path[1100];
static Uint32 g_session_next;

static double wall_now(void) { struct timespec ts; clock_gettime(CLOCK_REALTIME, &ts); return ts.tv_sec + ts.tv_nsec / 1e9; }

static void session_save(void) {
    if (remote_library_client()) return;               /* the slave plays nothing itself */
    Uint32 now = SDL_GetTicks();
    if (now < g_session_next) return;
    g_session_next = now + (getenv("OD2_TEST") ? 0 : 1000);   /* tests run faster than real time */
    if (!g_session_path[0]) snprintf(g_session_path, sizeof g_session_path, "%s/session.txt", g_data);
    if (g_resume[0].active || g_resume[1].active) return;   /* still putting the old set back */
    if (!g_eng.deck[0].track && !g_eng.deck[1].track) { remove(g_session_path); return; }
    char tmp[1120]; snprintf(tmp, sizeof tmp, "%s.tmp", g_session_path);
    FILE *f = fopen(tmp, "w"); if (!f) return;
    fprintf(f, "t %.3f\n", wall_now());
    for (int k = 0; k < 2; k++) {
        Deck *d = &g_eng.deck[k];
        if (!d->track) continue;
        fprintf(f, "d %d %d %d %d %.4f %.8f %.4f %.4f %.4f %.4f %.2f %s\n", k, d->playing || d->play_wait, d->sync, d->keylock,
                deck_seconds(d), d->tempo, d->volume, d->eq[0], d->eq[1], d->eq[2], d->trim_db, d->track->path);
    }
    if (fclose(f) == 0) plat_replace_file(tmp, g_session_path); else remove(tmp);
}

static void session_clean(void) { if (g_session_path[0]) remove(g_session_path); }

static void session_restore(void) {
    if (remote_library_client()) return;
    snprintf(g_session_path, sizeof g_session_path, "%s/session.txt", g_data);
    FILE *f = fopen(g_session_path, "r"); if (!f) return;
    char line[1400]; double t = 0; int n = 0;
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (line[0] == 't') { t = atof(line + 2); continue; }
        int k, pl, sy, kl, used = 0; double secs, tempo; float vol, e0, e1, e2, trim;
        if (sscanf(line, "d %d %d %d %d %lf %lf %f %f %f %f %f %n", &k, &pl, &sy, &kl, &secs, &tempo, &vol, &e0, &e1, &e2, &trim, &used) < 11 || !used) continue;
        if (k < 0 || k > 1 || !line[used]) continue;
        const char *path = line + used;
        struct stat st; if (stat(path, &st) != 0) { od2_log("resume: %s is gone", path); continue; }
        Resume *r = &g_resume[k];
        *r = (Resume){ 1, pl, sy, kl, secs, tempo, t, vol, { e0, e1, e2 }, trim, SDL_GetTicks() };
        Track *tr = track_load(path, g_eng.rate, g_cache, 1);
        deck_load(&g_eng.deck[k], tr);
        g_pending_cue[k] = 0;
        n++;
    }
    fclose(f);
    if (t > 0 && wall_now() - t > 900) {                       /* older than 15 min: not a crash in a set */
        for (int k = 0; k < 2; k++) g_resume[k].playing = 0;
    }
    if (n) { od2_log("resume: putting %d deck(s) back after a crash", n); ui_toast("ÅTERSTÄLLER EFTER KRASCH ..."); }
}

/* each frame: once a reloaded track has decoded far enough, put the deck back */
static void session_poll(void) {
    for (int k = 0; k < 2; k++) {
        Resume *r = &g_resume[k];
        if (!r->active) continue;
        Deck *d = &g_eng.deck[k];
        if (!d->track || SDL_GetTicks() - r->started > 30000) { r->active = 0; od2_log("resume: deck %c gave up", 'A' + k); continue; }
        if (atomic_load(&d->track->analysed) == 0) continue;
        double target = r->secs;
        if (r->playing && r->saved_at > 0) target += (wall_now() - r->saved_at) * (1 + r->tempo);
        int done = atomic_load(&d->track->decode_state) != 0;
        double len = done && d->track->total_frames > 0 ? (double)d->track->total_frames / d->track->rate : 0;
        if (len > 0 && target > len - 2) target = len - 2;
        if (target < 0) target = 0;
        if (atomic_load(&d->track->frames_ready) < (int64_t)((target + 4) * d->track->rate) && !done) continue;
        d->volume = r->volume; for (int i = 0; i < 3; i++) d->eq[i] = r->eq[i];
        deck_trim(d, r->trim);
        if (d->keylock != r->keylock) deck_keylock_toggle(d);
        if (fabs(r->tempo) <= d->range + 1e-9) deck_tempo_nudge(d, r->tempo - d->tempo);
        deck_seek_seconds(d, target);
        engine_lock(); d->cue = d->pos; engine_unlock();
        if (r->playing && !d->playing) deck_play(d);
        r->active = 0;
        if (r->sync && !d->sync) deck_sync_toggle(d);
        od2_log("resume: deck %c at %.1f s%s", 'A' + k, target, r->playing ? ", playing" : "");
        ui_toast("DECK %c TILLBAKA%s", 'A' + k, r->playing ? " -- SPELAR" : "");
    }
}
