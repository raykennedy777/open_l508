/* Stock-compatible Mode 1 self-test (MG 0xAB, 0xAC, 0xAD).
 *
 * Request: 32 (index, value) pairs + u32 sum, then 64 pairs + u32 sum. Fields of the first block:
 *   0 u32 frames 8..32      4 f32 timeout ms, <= 0 or >= 1000
 *   8 f32 range m 5..100   12 f32 range tolerance 0.01..5
 *  16 f32 speed |v| <= 30  20 f32 speed tolerance 0.01..5, < 0 = no speed test
 *  24 f32 echo level 60..100 dB    28 f32 level tolerance 3.5..6 dB, < 0 = no level test
 * The result has the mean, minimum and maximum ERROR of range, speed and level.
 * The second block (factory magic and dates) selects a wide sweep in stock. This firmware
 * always uses the normal sweep, so it ignores that block.
 */
#include "radar.h"

static struct {
    uint8_t req[240], cfg[32];
    bool running;
    uint32_t frames, hits, error, pass;
    float timeout, range, range_tol, vel, vel_tol, level, level_tol, elapsed;
    float sum[3], lo[3], hi[3];
} st;

static uint32_t check(void)
{
    if (st.frames > 32u) return 0x101;
    if (st.frames < 8u) return 0x102;
    if (st.timeout > 0.0f && st.timeout < 1000.0f) return 0x103;
    if (!(st.range >= 5.0f)) return 0x104;
    if (st.range > 100.0f) return 0x105;
    if (!(st.range_tol > 0.0f)) return 0x106;
    if (st.range_tol < 0.01f) return 0x107;
    if (st.range_tol > 5.0f) return 0x108;
    if (st.vel_tol >= 0.0f) {
        if (!(fm_abs(st.vel) <= 30.0f)) return 0x109;
        if (st.vel_tol < 0.01f) return 0x10A;
        if (st.vel_tol > 5.0f) return 0x10B;
    }
    if (st.level_tol >= 0.0f) {
        if (!(st.level >= 0.0f)) return 0x10C;
        if (st.level < 60.0f) return 0x10D;
        if (st.level > 100.0f) return 0x10E;
        if (st.level_tol < 3.5f) return 0x10F;
        if (st.level_tol > 6.0f) return 0x110;
    }
    return 0;
}

static uint32_t s_total, s_need;

void selftest_begin(const uint8_t req[240])
{
    uint32_t sum = 0;
    for (uint32_t i = 0; i < 240u; i++) {
        st.req[i] = req[i];
    }
    for (uint32_t i = 0; i < 32u; i++) {
        st.cfg[i] = 0;
    }
    bool good = true;
    for (uint32_t i = 0; i < 32u; i++) {
        uint8_t idx = req[2u * i];
        good &= idx < 32u;              /* stock writes past its buffer for a larger index */
        st.cfg[idx & 31u] = req[2u * i + 1u];
        sum += req[2u * i + 1u];
    }
    good &= sum == get_u32(req + 64);
    st.frames = get_u32(st.cfg);
    st.timeout = get_f32(st.cfg + 4);
    st.range = get_f32(st.cfg + 8);
    st.range_tol = get_f32(st.cfg + 12);
    st.vel = get_f32(st.cfg + 16);
    st.vel_tol = get_f32(st.cfg + 20);
    st.level = get_f32(st.cfg + 24);
    st.level_tol = get_f32(st.cfg + 28);
    st.hits = st.pass = 0;
    st.elapsed = 0.0f;
    for (uint32_t i = 0; i < 3u; i++) {
        st.sum[i] = st.hi[i] = 0.0f;
        st.lo[i] = 1e5f;
    }
    s_total = 0;
    s_need = st.frames;
    st.error = good ? check() : 0x2000u;
    st.running = st.error == 0u;
    if (st.running) {
        st.error = 1u;                  /* stock code for "not complete" */
    }
}

bool selftest_running(void) { return st.running; }

static void finish(uint32_t err)
{
    st.running = false;
    st.pass = 0;
    st.error = err;
    if (err != 0x200u && (float)st.hits * 100.0f <= 85.0f * (float)s_total) {
        st.error = 0x800u;
    } else if (err == 0u) {
        st.pass = 1u;
    }
}

void selftest_frame(const detection_t *d, uint32_t n, float dt_ms)
{
    if (!st.running) {
        return;
    }
    const detection_t *b = NULL;        /* detections are sorted by level */
    for (uint32_t i = 0; i < n && !b; i++) {
        if (fm_abs(d[i].range_m - st.range) <= st.range_tol
            && (st.vel_tol < 0.0f || fm_abs(d[i].closing_mps - st.vel) <= st.vel_tol)
            && (st.level_tol < 0.0f || fm_abs(d[i].mag_db - st.level) <= st.level_tol)) {
            b = &d[i];
        }
    }
    s_total++;
    if (b) {
        float e[3] = { fm_abs(b->range_m - st.range), fm_abs(b->closing_mps - st.vel),
                       fm_abs(b->mag_db - st.level) };
        st.hits++;
        for (uint32_t i = 0; i < 3u; i++) {
            st.sum[i] += e[i];
            st.lo[i] = e[i] < st.lo[i] ? e[i] : st.lo[i];
            st.hi[i] = e[i] > st.hi[i] ? e[i] : st.hi[i];
        }
    }
    st.elapsed += dt_ms;
    if (st.timeout > 0.0f && st.elapsed >= st.timeout) {
        finish(0x200u);
    } else if (s_total >= s_need || (s_total >= 16u && st.hits * 100u < 80u * s_total)) {
        finish(0u);
    }
}

void selftest_result(uint8_t out[240])
{
    uint8_t r[72] = { 0 };
    put_u32(r, st.pass);
    put_u32(r + 4, st.error);
    put_u32(r + 8, s_total);
    put_u32(r + 12, st.hits);
    put_u32(r + 16, s_total - st.hits);
    put_f32(r + 20, s_total ? 100.0f * (float)st.hits / (float)s_total : 0.0f);
    if (st.pass) {
        const float ref[3] = { st.range, st.vel, st.level };
        for (uint32_t i = 0; i < 3u; i++) {
            put_f32(r + 24 + 16u * i, st.sum[i] / (float)st.hits);
            put_f32(r + 28 + 16u * i, st.lo[i]);
            put_f32(r + 32 + 16u * i, st.hi[i]);
            put_f32(r + 36 + 16u * i, ref[i]);
        }
    }
    for (uint32_t i = 148; i < 240u; i++) {
        out[i] = st.req[i];
    }
    uint32_t sum = 0;
    for (uint32_t i = 0; i < 72u; i++) {        /* stock swaps index and value in odd pairs >= 32 */
        uint8_t idx = i < 32u ? st.req[2u * i] & 31u : (uint8_t)i;
        bool swap = i >= 32u && (i & 1u);
        out[2u * i + (swap ? 1u : 0u)] = idx;
        out[2u * i + (swap ? 0u : 1u)] = r[idx];
        sum += r[idx];
    }
    put_u32(out + 144, sum);
}
