#include "l508/target_tracker.h"

#include "l508/string_compat.h"

static float fabsf_local(float v)
{
    return v < 0.0f ? -v : v;
}

void l508_tracker_default_config(l508_tracker_config_t *cfg)
{
    cfg->match_gate_m = 2.0f;
    cfg->warning_range_m = 50.0f;
    cfg->min_closing_mps = 0.5f;
    cfg->rearm_range_factor = 1.2f;
    cfg->projection_per_frame = 0.125f;
    cfg->target_ttl_frames = 13;
    cfg->presence_clear_frames = 22;
}

void l508_tracker_init(l508_tracker_t *t, const l508_tracker_config_t *cfg)
{
    memset(t, 0, sizeof(*t));
    if (cfg != 0) {
        t->cfg = *cfg;
    } else {
        l508_tracker_default_config(&t->cfg);
    }
    t->next_id = 1;
}

static void compact(l508_tracker_t *t)
{
    uint8_t w = 0;
    for (uint8_t i = 0; i < t->num_tracks; i++) {
        if (t->tracks[i].age < t->cfg.target_ttl_frames &&
            t->tracks[i].range_m > 0.0f) {
            if (w != i) {
                t->tracks[w] = t->tracks[i];
            }
            w++;
        }
    }
    t->num_tracks = w;
}

void l508_tracker_update(l508_tracker_t *t, const l508_target_report_t *report,
                         l508_warning_cb_t cb, void *user)
{
    t->frames++;

    /* Project all existing tracks by one frame (stock 0.125 per frame). */
    for (uint8_t i = 0; i < t->num_tracks; i++) {
        l508_track_t *tr = &t->tracks[i];
        tr->range_m -= tr->closing_mps * t->cfg.projection_per_frame;
    }

    uint8_t matched[L508_TRACKER_MAX_TRACKS] = {0};
    uint8_t observed = report->count;
    if (observed > L508_MAX_TARGETS) {
        observed = L508_MAX_TARGETS;
    }

    for (uint8_t o = 0; o < observed; o++) {
        float r = report->targets[o].range_m;
        float v = report->targets[o].closing_mps;
        int best = -1;
        float best_d = t->cfg.match_gate_m;
        for (uint8_t i = 0; i < t->num_tracks; i++) {
            if (matched[i]) {
                continue;
            }
            float d = fabsf_local(t->tracks[i].range_m - r);
            if (d <= best_d) {
                best_d = d;
                best = (int)i;
            }
        }
        if (best >= 0) {
            l508_track_t *tr = &t->tracks[best];
            tr->range_m = r;
            tr->closing_mps = v;
            tr->age = 0;
            matched[best] = 1;
            /* Re-arm if the same vehicle has clearly passed and is receding. */
            if (tr->warned && v < 0.0f &&
                r > t->cfg.warning_range_m * t->cfg.rearm_range_factor) {
                tr->warned = 0;
            }
        } else if (t->num_tracks < L508_TRACKER_MAX_TRACKS) {
            uint8_t idx = t->num_tracks++;
            l508_track_t *tr = &t->tracks[idx];
            tr->range_m = r;
            tr->closing_mps = v;
            tr->age = 0;
            tr->warned = 0;
            tr->id = t->next_id++;
            if (t->next_id == 0) {
                t->next_id = 1;
            }
            matched[idx] = 1;
        } else {
            /* Replace the oldest unmatched track (should be rare; max 8). */
            uint8_t victim = 0;
            uint8_t oldest = 0;
            for (uint8_t i = 0; i < t->num_tracks; i++) {
                if (!matched[i] && t->tracks[i].age >= oldest) {
                    oldest = t->tracks[i].age;
                    victim = i;
                }
            }
            l508_track_t *tr = &t->tracks[victim];
            tr->range_m = r;
            tr->closing_mps = v;
            tr->age = 0;
            tr->warned = 0;
            tr->id = t->next_id++;
            if (t->next_id == 0) {
                t->next_id = 1;
            }
            matched[victim] = 1;
        }
    }

    /* Age unmatched tracks and expire after target_ttl_frames misses. */
    for (uint8_t i = 0; i < t->num_tracks; i++) {
        if (!matched[i]) {
            if (t->tracks[i].age < 255) {
                t->tracks[i].age++;
            }
        }
    }
    compact(t);

    /* Per-track warning decision: a new/unwarned approaching track gets its
     * own warning immediately; no shared counter can suppress it. */
    for (uint8_t i = 0; i < t->num_tracks; i++) {
        l508_track_t *tr = &t->tracks[i];
        if (!tr->warned && tr->closing_mps >= t->cfg.min_closing_mps &&
            tr->range_m <= t->cfg.warning_range_m && tr->range_m > 0.0f) {
            tr->warned = 1;
            t->warnings_issued++;
            if (cb != 0) {
                cb(user, tr);
            }
        }
    }

    /* Presence flag retains stock timing: 22 consecutive empty reports. */
    if (report->count > 0) {
        t->empty_reports = 0;
        t->presence = 1;
    } else {
        if (t->empty_reports < 255) {
            t->empty_reports++;
        }
        if (t->empty_reports >= t->cfg.presence_clear_frames) {
            t->presence = 0;
        }
    }
}
