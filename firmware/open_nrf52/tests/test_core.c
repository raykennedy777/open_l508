#include <stdio.h>
#include <string.h>

#include "l508/battery.h"
#include "l508/radar_protocol.h"
#include "l508/target_tracker.h"

static int fail_count;

#define CHECK(cond, msg)                                                     \
    do {                                                                     \
        if (!(cond)) {                                                       \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, msg);             \
            fail_count++;                                                    \
        }                                                                    \
    } while (0)

static void put_u32le(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static void put_f32le(uint8_t *p, float f)
{
    uint32_t bits;
    memcpy(&bits, &f, 4);
    put_u32le(p, bits);
}

static void make_report(l508_target_report_t *r, uint8_t count,
                        const float *ranges, const float *speeds)
{
    memset(r, 0, sizeof(*r));
    r->count = count;
    for (uint8_t i = 0; i < count && i < L508_MAX_TARGETS; i++) {
        r->targets[i].range_m = ranges[i];
        r->targets[i].closing_mps = speeds[i];
    }
}

static float last_warn_range;
static int warn_calls;
static void warn_cb(void *user, const l508_track_t *tr)
{
    (void)user;
    warn_calls++;
    last_warn_range = tr->range_m;
}

static void test_parser_and_target_parse(void)
{
    uint8_t payload[80];
    memset(payload, 0, sizeof(payload));
    payload[4] = 2;
    put_f32le(payload + 8, 60.0f);
    put_f32le(payload + 12, 8.0f);
    put_f32le(payload + 16, 30.0f);
    put_f32le(payload + 20, 4.0f);

    uint8_t frame[8 + 80];
    uint16_t n = 0;
    frame[n++] = 'A';
    frame[n++] = 'T';
    frame[n++] = 0xAA;
    frame[n++] = (uint8_t)sizeof(frame);
    frame[n++] = 7; /* seq */
    memcpy(frame + n, payload, sizeof(payload));
    n += sizeof(payload);
    uint8_t sum = 0;
    for (uint16_t i = 0; i < n; i++) {
        sum = (uint8_t)(sum + frame[i]);
    }
    frame[n++] = sum;
    frame[n++] = '\r';
    frame[n++] = '\n';
    CHECK(n == sizeof(frame), "AT frame size");

    l508_at_parser_t parser;
    l508_at_parser_init(&parser);
    /* Prepend noise to exercise resynchronisation. */
    l508_at_frame_t f;
    int got = 0;
    const uint8_t noise[] = {'x', 'y', 'A', 'z'};
    for (size_t i = 0; i < sizeof(noise); i++) {
        got += l508_at_parser_feed(&parser, noise[i], &f);
    }
    for (size_t i = 0; i < sizeof(frame); i++) {
        got += l508_at_parser_feed(&parser, frame[i], &f);
    }
    CHECK(got == 1, "parser finds one frame after noise");
    CHECK(f.type == 0xAA && f.seq == 7, "frame type/seq");
    CHECK(f.payload_len == 80, "payload length 80");

    l508_target_report_t r;
    CHECK(l508_parse_target_report(f.payload, f.payload_len, &r) == 0,
          "parse target report");
    CHECK(r.count == 2, "count");
    CHECK(r.targets[0].range_m > 59.9f && r.targets[0].range_m < 60.1f,
          "range 0");
    CHECK(r.targets[0].closing_mps > 7.9f && r.targets[0].closing_mps < 8.1f,
          "speed 0");
    CHECK(r.targets[1].range_m > 29.9f && r.targets[1].range_m < 30.1f,
          "range 1");

    /* Corrupt checksum must be rejected. */
    l508_at_parser_init(&parser);
    frame[sizeof(frame) - 3] ^= 0x55;
    got = 0;
    for (size_t i = 0; i < sizeof(frame); i++) {
        got += l508_at_parser_feed(&parser, frame[i], &f);
    }
    CHECK(got == 0, "bad checksum rejected");
}

static void test_mg_builder(void)
{
    uint8_t out[16];
    uint16_t n = l508_build_mg_simple(0x00, out, sizeof(out));
    const uint8_t expect[] = {0x4d, 0x47, 0x00, 0x07, 0x9b, 0x0d, 0x0a};
    CHECK(n == sizeof(expect), "MG 00 length");
    CHECK(memcmp(out, expect, sizeof(expect)) == 0, "MG 00 exact bytes");

    n = l508_build_mg_simple(0xAC, out, sizeof(out));
    const uint8_t expect_ac[] = {0x4d, 0x47, 0xac, 0x07, 0x47, 0x0d, 0x0a};
    CHECK(n == sizeof(expect_ac) && memcmp(out, expect_ac, n) == 0,
          "MG AC exact bytes");

    uint8_t payload[3] = {1, 2, 3};
    n = l508_build_mg_frame(0x55, payload, 3, out, sizeof(out));
    CHECK(n == 10, "MG payload length");
    CHECK(out[3] == 10, "MG len byte");
    uint8_t sum = 0;
    for (uint16_t i = 0; i < 7; i++) {
        sum = (uint8_t)(sum + out[i]);
    }
    CHECK(out[7] == sum, "MG checksum covers header+payload");
    CHECK(out[8] == '\r' && out[9] == '\n', "MG CRLF");
}

static void test_tracker_bugfix(void)
{
    l508_tracker_config_t cfg;
    l508_tracker_default_config(&cfg);
    l508_tracker_t t;
    l508_tracker_init(&t, &cfg);

    warn_calls = 0;
    l508_target_report_t r;
    float ranges[2];
    float speeds[2];

    /* 1. One approach triggers exactly one warning while it persists. */
    ranges[0] = 45.0f; speeds[0] = 8.0f;
    make_report(&r, 1, ranges, speeds);
    l508_tracker_update(&t, &r, warn_cb, 0);
    l508_tracker_update(&t, &r, warn_cb, 0);
    CHECK(warn_calls == 1, "one warning per approach");
    CHECK(t.presence == 1, "presence set");
    CHECK(last_warn_range <= 45.0f && last_warn_range > 44.0f,
          "warning range projected");

    /* 2. Vehicle 1 leaves: after 13 empty reports its track expires, but the
     * stock presence flag is still 1 until 22 empty reports.  A new vehicle
     * arriving at that moment (14 empties) MUST still warn: stock 0.116's
     * shared counter suppresses this case. */
    l508_target_report_t empty;
    memset(&empty, 0, sizeof(empty));
    for (int i = 0; i < 14; i++) {
        l508_tracker_update(&t, &empty, warn_cb, 0);
    }
    CHECK(t.num_tracks == 0, "old track expired after 13 misses");
    CHECK(t.presence == 1, "presence still set at 14 empties (stock timing)");
    CHECK(warn_calls == 1, "no extra warning while empty");

    ranges[0] = 40.0f; speeds[0] = 5.0f;
    make_report(&r, 1, ranges, speeds);
    l508_tracker_update(&t, &r, warn_cb, 0);
    CHECK(warn_calls == 2, "second vehicle warns despite presence still set");
    CHECK(t.warnings_issued == 2, "warning count");

    /* 3. Two simultaneous approaches each get a warning. */
    l508_tracker_t t2;
    l508_tracker_init(&t2, &cfg);
    warn_calls = 0;
    ranges[0] = 45.0f; speeds[0] = 5.0f;
    ranges[1] = 40.0f; speeds[1] = 6.0f;
    make_report(&r, 2, ranges, speeds);
    l508_tracker_update(&t2, &r, warn_cb, 0);
    CHECK(warn_calls == 2, "two simultaneous tracks warn independently");

    /* 4. Presence clears after 22 empty reports. */
    for (int i = 0; i < 22; i++) {
        l508_tracker_update(&t, &empty, warn_cb, 0);
    }
    CHECK(t.presence == 0, "presence clears after 22 empties");
    CHECK(t.num_tracks == 0, "all tracks gone after long quiet");
}

static void test_projection(void)
{
    l508_tracker_config_t cfg;
    l508_tracker_default_config(&cfg);
    l508_tracker_t t;
    l508_tracker_init(&t, &cfg);
    warn_calls = 0;

    l508_target_report_t r;
    float ranges[1] = {30.0f};
    float speeds[1] = {8.0f};
    make_report(&r, 1, ranges, speeds);
    l508_tracker_update(&t, &r, warn_cb, 0);
    CHECK(warn_calls == 1, "close target warns");

    l508_target_report_t empty;
    memset(&empty, 0, sizeof(empty));
    for (int i = 0; i < 12; i++) {
        l508_tracker_update(&t, &empty, warn_cb, 0);
    }
    CHECK(t.num_tracks == 1, "target survives 12 misses");
    /* After 12 projections range = 30 - 8*0.125*12 = 18.0; observe 19.0. */
    ranges[0] = 19.0f; speeds[0] = 8.0f;
    make_report(&r, 1, ranges, speeds);
    l508_tracker_update(&t, &r, warn_cb, 0);
    CHECK(t.num_tracks == 1, "observation merges with projected track");
    CHECK(warn_calls == 1, "same approach does not re-warn");

    for (int i = 0; i < 13; i++) {
        l508_tracker_update(&t, &empty, warn_cb, 0);
    }
    CHECK(t.num_tracks == 0, "13 misses expire track");
}

static void test_battery(void)
{
    CHECK(l508_battery_percent_from_volts(4.2048f, 0) == 100, "4.2048V = 100");
    CHECK(l508_battery_percent_from_volts(4.3f, 0) == 100, "above table = 100");
    CHECK(l508_battery_percent_from_volts(3.7609f, 0) == 50, "3.7609V = 50");
    CHECK(l508_battery_percent_from_volts(3.7609f, 1) == 55, "stock +5 offset");
    CHECK(l508_battery_percent_from_volts(3.2454f, 0) == 1, "3.2454V = 1");
    CHECK(l508_battery_percent_from_volts(3.0f, 0) == 0, "below table = 0");
    CHECK(l508_battery_percent_from_volts(3.5619f, 0) == 5, "5% boundary no +5");

    uint16_t samples[5] = {1000, 1000, 1000, 1000, 1002};
    CHECK(l508_battery_average_raw(samples, 5) == 1000, "rounded average");

    l508_battery_cal_t cal;
    l508_battery_default_cal(&cal);
    /* 1790 * 0.002344 = 4.1957 V -> 99% */
    CHECK(l508_battery_percent_from_raw(&cal, 1790, 0) == 99,
          "raw conversion");
}

int main(void)
{
    test_parser_and_target_parse();
    test_mg_builder();
    test_tracker_bugfix();
    test_projection();
    test_battery();
    if (fail_count == 0) {
        printf("all firmware core tests passed\n");
        return 0;
    }
    printf("%d failure(s)\n", fail_count);
    return 1;
}
