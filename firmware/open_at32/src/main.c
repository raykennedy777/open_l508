/* Open radar application for the L508 AT32F403A: boot order and frame loop. */
#include "at32_hw.h"
#include "mg_proto.h"

#define BOOT_WINDOW_MS   250u           /* only UART5 and recovery are active */
#define WARMUP_MS        25u
#define BASE_PERIOD_MS   95u            /* stock work time. Period = 95 ms + sleep_ms */
#define SELFTEST_PERIOD_MS 100u

static tune_t s_tune;
static tracker_t s_tracker;
static vco_comp_t s_vco;
static dsp_diag_t s_diag;
static detection_t s_det[MAX_DETS];
static bool s_selftest;
static uint32_t s_frames, s_capture_errors, s_dsp_us, s_awake_us, s_period_ms, s_ndet;
static uint32_t s_empty;
static uint32_t s_sleep_us;

int main(void);

/* ---- Protocol callbacks -------------------------------------------------------------------- */
void plat_uart_write(const uint8_t *p, uint32_t n) { hw_uart_write(p, n); }
bool plat_enter_bootloader(void) { return hw_recovery_enter(); }
void plat_clear_tagm(void) { hw_tagm_clear(); }

void plat_selftest_enter(const uint8_t req[240])
{
    selftest_begin(req);
    s_selftest = true;
}

void plat_selftest_exit(void)
{
    s_selftest = false;
    tracker_init(&s_tracker);
}

void plat_tune(const uint8_t p[240]) { tune_request(&s_tune, p); }

static void page_config(uint8_t *o)
{
    static const char tag[8] = BUILD_TAG;
    tune_pack(&s_tune, o);
    for (uint32_t i = 0; i < 8u; i++) {
        o[96u + i] = (uint8_t)tag[i];
    }
    put_u32(o + 104, hw_ms());
    put_u32(o + 108, s_frames);
    put_u32(o + 112, s_capture_errors);
    put_u32(o + 116, hw_uart_errors());
    put_u32(o + 120, s_dsp_us);
    put_u32(o + 124, s_awake_us);
    put_u32(o + 128, s_period_ms);
    put_u32(o + 132, tracker_live(&s_tracker));
    put_u32(o + 136, vco_dac(&s_vco));
}

static void page_spectrum(uint8_t *o)
{
    o[0] = 'D'; o[1] = 'I'; o[2] = 'A'; o[3] = '1';
    put_u32(o + 4, s_frames);
    put_u16(o + 8, s_diag.adc_min);
    put_u16(o + 10, s_diag.adc_max);
    put_u16(o + 12, s_diag.adc_clipped);
    put_u16(o + 14, s_ndet);
    put_f32(o + 16, s_diag.adc_mean);
    put_f32(o + 20, s_vco.ref);
    for (uint32_t i = 0; i < RANGE_BINS; i++) {
        o[32u + i] = s_diag.noise_hdb[i];
        o[96u + i] = s_diag.peak_hdb[i];
        o[160u + i] = s_diag.peak_dopp[i];
    }
}

static void page_tracks(uint8_t *o)
{
    o[0] = 'T'; o[1] = 'R'; o[2] = 'K'; o[3] = '1';
    put_u32(o + 4, s_frames);
    uint8_t *e = o + 16;
    for (uint32_t i = 0; i < MAX_TRACKS; i++, e += 14) {        /* 16 + 16 * 14 = 240 bytes */
        const track_t *t = &s_tracker.t[i];
        e[0] = (uint8_t)(t->state | (t->reported ? 0x80u : 0u));
        e[1] = (uint8_t)(t->hits > 255u ? 255u : t->hits);
        put_f32(e + 2, t->range_m);
        put_f32(e + 6, t->closing_mps);
        put_f32(e + 10, t->snr_db);
    }
}

void plat_readback(uint8_t out[240])
{
    for (uint32_t i = 0; i < 240u; i++) {
        out[i] = 0;
    }
    if (s_selftest) {
        selftest_result(out);
    } else if (s_tune.page == PAGE_SPECTRUM) {
        page_spectrum(out);
    } else if (s_tune.page == PAGE_TRACKS) {
        page_tracks(out);
    } else {
        page_config(out);
    }
}

/* ---- Frame loop ------------------------------------------------------------------------------ */
static void service(void)
{
    uint8_t b;
    while (hw_uart_get(&b)) {
        mg_rx(b, hw_ms());
    }
    mg_idle(hw_ms());
}

/* Answer commands until the time comes. Between commands the core sleeps. SysTick and UART5
 * wake it, so no command waits longer than 1 ms. */
static void wait_until(uint32_t start, uint32_t ms, bool sleep)
{
    for (;;) {
        service();
        if (hw_ms() - start >= ms) {
            return;
        }
        if (sleep) {
            uint32_t t = hw_us();
            hw_wfi();
            s_sleep_us += hw_us() - t;
        }
    }
}

static uint32_t frame_period(uint32_t reported)
{
    if (s_selftest) {
        return SELFTEST_PERIOD_MS;
    }
    /* The first hit of any track restores the full rate, before confirmation. */
    if (reported != 0u || tracker_live(&s_tracker) != 0u) {
        s_empty = 0;
    } else if (s_empty < s_tune.cfg.hold_frames) {
        s_empty++;
    }
    bool idle = (s_tune.cfg.flags & CFG_FLAG_ADAPTIVE_IDLE) && s_empty >= s_tune.cfg.hold_frames;
    return BASE_PERIOD_MS + (idle ? s_tune.cfg.idle_sleep_ms : s_tune.cfg.sleep_ms);
}

static void run_frame(void)
{
    static uint32_t last_ms;
    uint32_t t0 = hw_ms(), us0 = hw_us();
    s_sleep_us = 0;
    hw_kick();

    hw_rf_warmup(vco_dac(&s_vco));
    wait_until(t0, WARMUP_MS, (s_tune.cfg.flags & CFG_FLAG_WARMUP_WFI) != 0u);
    vco_sample(&s_vco, hw_temp_adc());
    uint32_t cap_ms = hw_ms();
    bool ok = hw_capture(vco_dac(&s_vco));
    float dt = (float)(cap_ms - last_ms) * 0.001f;
    last_ms = cap_ms;
    service();

    s_ndet = 0;
    if (ok) {
        uint32_t t = hw_us();
        s_ndet = dsp_process(&s_tune.cfg, s_selftest, s_det,
                             !s_selftest && s_tune.page == PAGE_SPECTRUM ? &s_diag : NULL);
        s_dsp_us = hw_us() - t;
    } else {
        s_capture_errors++;
    }

    uint32_t reported = 0;
    if (s_selftest) {
        selftest_frame(s_det, s_ndet, dt * 1000.0f);    /* stock sends no AT 0xAA in Mode 1 */
    } else {
        target_t out[MAX_REPORT];
        tracker_update(&s_tracker, &s_tune.cfg, s_det, s_ndet, dt);
        reported = tracker_report(&s_tracker, &s_tune.cfg, out);
        at_send_targets(out, reported);
    }
    s_frames++;
    s_period_ms = frame_period(reported);

    hw_idle_clock(true);
    wait_until(t0, s_period_ms, true);
    hw_idle_clock(false);
    s_awake_us = hw_us() - us0 - s_sleep_us;
}

int main(void)
{
    hw_clock_init();
    hw_uart_init();
    mg_init();
    tune_init(&s_tune);
    __asm volatile("cpsie i");
    hw_kick();
    wait_until(hw_ms(), BOOT_WINDOW_MS, true);

    dsp_init();
    vco_init(&s_vco);
    tracker_init(&s_tracker);
    hw_radar_init();
    for (;;) {
        run_frame();
    }
}
