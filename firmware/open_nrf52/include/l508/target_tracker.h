#ifndef L508_TARGET_TRACKER_H
#define L508_TARGET_TRACKER_H

#include <stdint.h>

#include "l508/radar_protocol.h"

#define L508_TRACKER_MAX_TRACKS 8

typedef struct {
    float match_gate_m;          /* max range difference to associate (2.0) */
    float warning_range_m;       /* warn when an approaching track is <= this (50.0) */
    float min_closing_mps;       /* minimum closing speed to warn (0.5) */
    float rearm_range_factor;    /* re-arm same track after it recedes past
                                    warning_range * factor (1.2) */
    float projection_per_frame;  /* stock 0.125 */
    uint8_t target_ttl_frames;   /* stock 13 missed reports */
    uint8_t presence_clear_frames; /* stock 22 empty reports */
} l508_tracker_config_t;

typedef struct {
    float range_m;
    float closing_mps;
    uint8_t age;       /* consecutive missed reports */
    uint8_t warned;    /* warning already issued for this approach */
    uint8_t id;
} l508_track_t;

typedef struct {
    l508_tracker_config_t cfg;
    l508_track_t tracks[L508_TRACKER_MAX_TRACKS];
    uint8_t num_tracks;
    uint8_t presence;        /* 0/1, stock presence flag semantics */
    uint8_t empty_reports;
    uint32_t frames;
    uint8_t next_id;
    uint32_t warnings_issued;
} l508_tracker_t;

typedef void (*l508_warning_cb_t)(void *user, const l508_track_t *track);

void l508_tracker_default_config(l508_tracker_config_t *cfg);
void l508_tracker_init(l508_tracker_t *t, const l508_tracker_config_t *cfg);

/* Feed one target report. Invokes cb once for each newly warned approach.
 * Unlike stock 0.116 (single shared counter decremented per warning and only
 * reset after a quiet period), warning eligibility is tracked per track and
 * re-armed when that track expires or recedes, so a following vehicle always
 * gets its own warning even while the old presence flag is still set. */
void l508_tracker_update(l508_tracker_t *t, const l508_target_report_t *report,
                         l508_warning_cb_t cb, void *user);

#endif /* L508_TARGET_TRACKER_H */
