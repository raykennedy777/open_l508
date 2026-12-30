/* Alpha-beta tracker, report filter and target order. */
#include "radar.h"

#define GATE_RANGE_M  5.0f
#define GATE_VEL_MPS  2.5f
#define ALPHA_RANGE   0.5f
#define ALPHA_VEL     0.5f      /* Doppler measures speed directly */
#define BETA          0.05f     /* range innovation into speed */
#define SNR_SMOOTH    0.4f
#define COAST_FAR     6u        /* missed frames before a confirmed track ends */
#define COAST_NEAR    12u       /* the same below 15 m: the vehicle passes the rider */
#define PERSIST_HITS  8u        /* so many hits prove a target in spite of low SNR */
#define FAR_RANGE_M   110.0f

void tracker_init(tracker_t *tr)
{
    for (uint32_t i = 0; i < MAX_TRACKS; i++) {
        tr->t[i] = (track_t){ 0 };
    }
}

uint32_t tracker_live(const tracker_t *tr)
{
    uint32_t n = 0;
    for (uint32_t i = 0; i < MAX_TRACKS; i++) {
        n += tr->t[i].state != 0u;
    }
    return n;
}

static void track_hit(track_t *t, const radar_cfg_t *cfg, const detection_t *d, float dt)
{
    float er = d->range_m - t->range_m;
    t->range_m += ALPHA_RANGE * er;
    t->closing_mps += ALPHA_VEL * (d->closing_mps - t->closing_mps) - BETA * er / dt;
    t->snr_db += SNR_SMOOTH * (d->snr_db - t->snr_db);
    t->misses = 0;
    if (t->hits < 0xFFFFu) {
        t->hits++;
    }
    if (t->state == 1u && t->hits >= cfg->confirm_hits) {
        t->state = 2u;
    }
}

static void track_miss(track_t *t)
{
    t->misses++;
    uint32_t limit = t->state == 1u ? 2u : (t->range_m < 15.0f ? COAST_NEAR : COAST_FAR);
    if (t->misses >= limit) {
        t->state = 0;
    }
}

void tracker_update(tracker_t *tr, const radar_cfg_t *cfg, const detection_t *d, uint32_t n, float dt)
{
    uint32_t used_t = 0, used_d = 0;    /* bit masks */
    if (dt < 0.02f) {
        dt = 0.02f;
    } else if (dt > 1.0f) {
        dt = 1.0f;
    }
    for (uint32_t i = 0; i < MAX_TRACKS; i++) {
        tr->t[i].range_m -= tr->t[i].closing_mps * dt;
    }
    /* Closest pair first. Confirmed tracks have priority over tentative tracks. */
    for (uint32_t state = 2u; state >= 1u; state--) {
        for (;;) {
            float best = 1.0f;
            uint32_t bt = MAX_TRACKS, bd = 0;
            for (uint32_t i = 0; i < MAX_TRACKS; i++) {
                if (tr->t[i].state != state || (used_t >> i & 1u)) {
                    continue;
                }
                for (uint32_t j = 0; j < n; j++) {
                    if (used_d >> j & 1u) {
                        continue;
                    }
                    float er = (d[j].range_m - tr->t[i].range_m) * (1.0f / GATE_RANGE_M);
                    float ev = (d[j].closing_mps - tr->t[i].closing_mps) * (1.0f / GATE_VEL_MPS);
                    float c = er * er + ev * ev;
                    if (c < best) {
                        best = c;
                        bt = i;
                        bd = j;
                    }
                }
            }
            if (bt == MAX_TRACKS) {
                break;
            }
            used_t |= 1u << bt;
            used_d |= 1u << bd;
            track_hit(&tr->t[bt], cfg, &d[bd], dt);
        }
    }
    for (uint32_t i = 0; i < MAX_TRACKS; i++) {
        track_t *t = &tr->t[i];
        if (t->state != 0u && !(used_t >> i & 1u)) {
            track_miss(t);
        }
        if (t->state != 0u && t->range_m < 0.5f) {
            t->state = 0;               /* the vehicle has passed */
        }
    }
    /* A strong approaching echo that no track used starts a new track. */
    for (uint32_t j = 0; j < n; j++) {
        if ((used_d >> j & 1u) || !d[j].strong || d[j].closing_mps < cfg->min_closing_mps) {
            continue;
        }
        for (uint32_t i = 0; i < MAX_TRACKS; i++) {
            if (tr->t[i].state == 0u) {
                tr->t[i] = (track_t){ .state = 1u, .hits = 1u, .range_m = d[j].range_m,
                                      .closing_mps = d[j].closing_mps, .snr_db = d[j].snr_db };
                break;
            }
        }
    }
}

/* The stock filter decides once, at confirmation, and never clears the result. This filter
 * looks at the present range, speed and SNR in each frame. A reported track stays reported. */
static bool reportable(track_t *t, const radar_cfg_t *cfg)
{
    static const float ttc_gate[3] = { 6.5f, 5.0f, 4.0f };
    if (t->state != 2u) {
        return false;
    }
    if (t->reported) {
        return t->closing_mps > -1.5f;  /* a vehicle that follows at equal speed stays visible */
    }
    if (t->closing_mps < cfg->min_closing_mps) {
        return false;
    }
    if (t->hits < PERSIST_HITS) {
        if (t->range_m > FAR_RANGE_M && t->snr_db < cfg->far_snr_db) {
            return false;
        }
        if (t->range_m < cfg->ttc_range_m) {
            float ttc = t->range_m / t->closing_mps;
            for (uint32_t i = 0; i < 3u; i++) {
                if (ttc < ttc_gate[i] && t->snr_db < cfg->snr_db[i]) {
                    return false;
                }
            }
        }
    }
    t->reported = true;
    return true;
}

uint32_t tracker_report(tracker_t *tr, const radar_cfg_t *cfg, target_t out[MAX_REPORT])
{
    target_t all[MAX_TRACKS];
    uint32_t n = 0;
    for (uint32_t i = 0; i < MAX_TRACKS; i++) {         /* nearest first, as in stock */
        track_t *t = &tr->t[i];
        if (!reportable(t, cfg)) {
            continue;
        }
        uint32_t j = n++;
        for (; j > 0u && all[j - 1u].range_m > t->range_m; j--) {
            all[j] = all[j - 1u];
        }
        all[j] = (target_t){ t->range_m, t->closing_mps };
    }
    uint32_t m = 0;
    for (uint32_t i = 0; i < n && m < MAX_REPORT; i++) {
        bool shadow = false;            /* a second echo of the same vehicle */
        for (uint32_t j = 0; j < m; j++) {
            shadow |= all[i].range_m - out[j].range_m < cfg->shadow_m
                      && fm_abs(all[i].closing_mps - out[j].closing_mps) < 1.0f;
        }
        if (!shadow) {
            out[m++] = all[i];
        }
    }
    return m;
}
