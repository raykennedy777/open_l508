/* Host unit tests of all code that does not touch hardware. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mg_proto.h"

static int s_checks, s_fail;
#define CHECK(c) do { s_checks++; if (!(c)) { s_fail++; printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
#define NEAR(a, b, tol) do { double a_ = (a), b_ = (b); s_checks++; if (!(fabs(a_ - b_) <= (tol))) { \
    s_fail++; printf("FAIL %s:%d: %s = %g, expected %g +- %g\n", __FILE__, __LINE__, #a, a_, b_, (double)(tol)); } } while (0)

/* ---- Fake platform ------------------------------------------------------------------------- */
static uint8_t tx[4096];
static uint32_t tx_n, boot_calls, tagm_clears, st_enter, st_exit;
static bool boot_ok = false;
static radar_cfg_t cfg;
static tune_t tune;
void plat_uart_write(const uint8_t *p, uint32_t n) { memcpy(tx + tx_n, p, n); tx_n += n; }
bool plat_enter_bootloader(void) { boot_calls++; return boot_ok; }
void plat_clear_tagm(void) { tagm_clears++; }
void plat_selftest_enter(const uint8_t *r) { selftest_begin(r); st_enter++; }
void plat_selftest_exit(void) { st_exit++; }
void plat_tune(const uint8_t *p) { tune_request(&tune, p); }
void plat_readback(uint8_t *o) { memset(o, 0, 240); tune_pack(&tune, o); }

static double gauss(void)
{
    double u = (rand() + 1.0) / (RAND_MAX + 2.0), v = (rand() + 1.0) / (RAND_MAX + 2.0);
    return sqrt(-2.0 * log(u)) * cos(2.0 * M_PI * v);
}

typedef struct { double r, v, amp; } echo_t;
static void scene(const echo_t *e, int n, double sigma)
{
    for (uint32_t c = 0; c < CHIRPS; c++) {
        uint16_t *d = dsp_chirp_slot(c);
        for (uint32_t i = 0; i < FFT_N; i++) {
            double s = 2048.0 + sigma * gauss();
            for (int k = 0; k < n; k++) {
                s += e[k].amp * cos(2.0 * M_PI * (e[k].r / RANGE_BIN_M * i - e[k].v / VEL_BIN_MPS * c) / 128.0 + k);
            }
            s = s < 0 ? 0 : (s > 4095 ? 4095 : s);
            d[i] = (uint16_t)lrint(s);
        }
    }
}

static void test_math(void)
{
    for (double x = 1e-6; x < 1e15; x *= 1.37) {
        NEAR(fm_log2((float)x), log2((double)(float)x), 6e-6 + 2e-7 * fabs(log2(x)));
    }
    for (double x = -20; x < 40; x += 0.37) {
        NEAR(fm_exp2((float)x) / exp2(x), 1.0, 4e-6);
    }
    for (double t = 0; t <= 1.0; t += 1.0 / 512) {
        NEAR(fm_sin_2pi((float)t), sin(2 * M_PI * t), 5e-7);
    }
    NEAR(fm_from_db(16.0f), pow(10, 1.6), 1e-3);
}

static void test_fft(void)
{
    static float x[256];
    double in[256], worst = 0, peak = 0;
    for (int i = 0; i < 256; i++) {
        in[i] = x[i] = (float)(2000.0 * gauss());
    }
    fft128(x);
    for (int k = 0; k < 128; k++) {         /* against a float64 DFT */
        double re = 0, im = 0;
        for (int n = 0; n < 128; n++) {
            double a = -2 * M_PI * ((k * n) % 128) / 128;
            re += in[2 * n] * cos(a) - in[2 * n + 1] * sin(a);
            im += in[2 * n] * sin(a) + in[2 * n + 1] * cos(a);
        }
        worst = fmax(worst, hypot(re - (double)x[2 * k], im - (double)x[2 * k + 1]));
        peak = fmax(peak, hypot(re, im));
    }
    CHECK(worst / peak < 1e-6);
    double s = 0;
    for (int i = 0; i < 128; i++) {
        s += (double)fft_hann()[i];
    }
    NEAR(s, 64.0, 1e-4);
    printf("  FFT error: %.1e of the peak\n", worst / peak);
}

static void test_geometry(void)
{
    detection_t d[MAX_DETS];
    double er = 0, ev = 0;
    for (double r = 6.3; r < 145; r += 9.7) {
        for (double v = -1.0; v < 30.2; v += 5.3) {
            scene(&(echo_t){ r, v, 60 }, 1, 3);
            uint32_t n = dsp_process(&cfg, false, d, NULL);
            CHECK(n == 1);
            if (n) {
                er = fmax(er, fabs((double)d[0].range_m - r));
                ev = fmax(ev, fabs((double)d[0].closing_mps - v));
            }
        }
    }
    CHECK(er < 0.25 && ev < 0.06);
    printf("  range error <= %.2f m, speed error <= %.3f m/s\n", er, ev);
    /* Scale: A counts at a bin centre give 2048 A */
    scene(&(echo_t){ 24.0, 4.9, 40 }, 1, 1);
    uint32_t n = dsp_process(&cfg, false, d, NULL);
    CHECK(n == 1);
    NEAR(d[0].mag_db, 20 * log10(2048.0 * 40), 0.05);
    for (int m = 0; m < 151; m += 10) {
        CHECK(dsp_floor_db((float)m) > 40 && dsp_floor_db((float)m) < 81);
    }
}

static void test_cfar(void)
{
    detection_t d[MAX_DETS];
    dsp_diag_t g;
    uint32_t alarms[2] = { 0, 0 };
    radar_cfg_t c = cfg;
    c.mag_offset_db = -20;                  /* disable the magnitude table: CFAR alone */
    for (int f = 0; f < 40; f++) {
        for (int m = 0; m < 2; m++) {
            c.cfar_mode = (uint8_t)m;
            scene(NULL, 0, 200);
            alarms[m] += dsp_process(&c, true, d, m ? &g : NULL);
        }
    }
    printf("  noise only, 40 frames of 8192 cells: OS %u, CA %u false peaks\n", alarms[0], alarms[1]);
    CHECK(alarms[0] <= 3 && alarms[1] <= 1);
    double want = 20 * log10(200 * 48.0);   /* noise rms after the Hann transform */
    for (uint32_t r = 2; r < 62; r++) {
        NEAR(g.noise_hdb[r] * 0.5, want, 2.5);
    }
    NEAR(g.adc_mean, 2048, 8);

    /* SNR estimate of both modes */
    for (int m = 0; m < 2; m++) {
        c.cfar_mode = (uint8_t)m;
        double sum = 0;
        for (int f = 0; f < 20; f++) {
            scene(&(echo_t){ 48, 9.8, 20 }, 1, 40);
            uint32_t n = dsp_process(&c, false, d, NULL);
            CHECK(n >= 1);
            sum += n ? (double)d[0].snr_db : 0;
        }
        NEAR(sum / 20, 20 * log10(2048.0 * 20 / (48.0 * 40)), 1.0);
    }

    /* Two motorbikes with a car in their training cells: OS keeps them, CA hides them. */
    echo_t e[3] = { { 48, 16, 200 }, { 48, 12.5, 6 }, { 48, 19.5, 6 } };
    uint32_t seen[2];
    for (int m = 0; m < 2; m++) {
        c.cfar_mode = (uint8_t)m;
        c.mag_offset_db = 0;
        scene(e, 3, 10);
        seen[m] = dsp_process(&c, false, d, NULL);
    }
    CHECK(seen[0] >= 1);
    /* a strong echo must not make sidelobe targets */
    scene(&(echo_t){ 31, 13.3, 1800 }, 1, 2);
    CHECK(dsp_process(&cfg, false, d, NULL) == 1);
    /* full scale and constant input */
    scene(&(echo_t){ 31, 13.3, 5000 }, 1, 2);
    CHECK(dsp_process(&cfg, false, d, &g) >= 1 && g.adc_clipped > 1000);
    scene(NULL, 0, 0);
    CHECK(dsp_process(&cfg, false, d, NULL) == 0);
}

/* Moves the scene and returns the first report range of echo 0, or 0. */
static tracker_t tr;
static double drive(echo_t *e, int n, double sigma, int frames, target_t *last, uint32_t *count)
{
    detection_t d[MAX_DETS];
    target_t t[MAX_REPORT];
    double first = 0;
    for (int f = 0; f < frames; f++) {
        scene(e, n, sigma);
        uint32_t m = dsp_process(&cfg, false, d, NULL);
        tracker_update(&tr, &cfg, d, m, 0.125f);
        *count = tracker_report(&tr, &cfg, t);
        for (uint32_t i = 1; i < *count; i++) {
            CHECK(t[i - 1].range_m <= t[i].range_m);
        }
        if (n && *count && first == 0) {
            first = e[0].r;
        }
        memcpy(last, t, sizeof t);
        for (int i = 0; i < n; i++) {
            e[i].r -= e[i].v * 0.125;
        }
    }
    return first;
}

static void test_tracker(void)
{
    target_t t[MAX_REPORT];
    uint32_t n;
    tracker_init(&tr);
    echo_t car = { 100, 10, 40 };
    double first = drive(&car, 1, 3, 30, t, &n);
    CHECK(n == 1 && first > 94);
    NEAR(t[0].range_m, car.r + 1.25, 0.7);
    NEAR(t[0].closing_mps, 10, 0.2);

    /* Weak fast motorbike at short range: stock hides it until its track ends. */
    tracker_init(&tr);
    echo_t bike = { 45, 12, 10.5 };
    first = drive(&bike, 1, 40, 20, t, &n);
    printf("  weak motorbike (SNR 21 dB) from 45 m: first report at %.1f m\n", first);
    CHECK(n == 1 && first > 30);

    /* Three vehicles, sorted, one at equal speed after its report */
    tracker_init(&tr);
    echo_t e[3] = { { 90, 8, 60 }, { 40, 5, 60 }, { 65, 12, 30 } };
    drive(e, 3, 5, 10, t, &n);
    CHECK(n == 3);
    NEAR(t[0].range_m, 40 - 9 * 0.625, 0.7);
    NEAR(t[1].range_m, 65 - 9 * 1.5, 1.0);
    NEAR(t[2].range_m, 90 - 9 * 1.0, 0.8);
    for (; e[1].v > 0; e[1].v -= 0.5) {
        drive(&e[1], 1, 5, 1, t, &n);
    }
    drive(&e[1], 1, 5, 20, t, &n);
    CHECK(n == 1);
    NEAR(t[0].closing_mps, 0, 0.3);

    /* Receding traffic and noise make no report */
    tracker_init(&tr);
    echo_t away = { 20, -12, 200 };
    CHECK(drive(&away, 1, 3, 20, t, &n) == 0);
    tracker_init(&tr);
    CHECK(drive(NULL, 0, 40, 150, t, &n) == 0);
    CHECK(tracker_live(&tr) == 0);

    /* The vehicle passes: the report ends near 0 m, and the track ends */
    tracker_init(&tr);
    echo_t pass = { 30, 10, 200 };
    drive(&pass, 1, 3, 21, t, &n);          /* now at 3.75 m */
    CHECK(n == 1);
    float r = t[0].range_m;
    drive(NULL, 0, 3, 2, t, &n);
    CHECK(n == 1 && t[0].range_m < r);      /* coasts */
    drive(NULL, 0, 3, 12, t, &n);
    CHECK(n == 0 && tracker_live(&tr) == 0);

    /* More than 8 targets */
    tracker_init(&tr);
    detection_t d[12];
    for (int f = 0; f < 6; f++) {
        for (int i = 0; i < 12; i++) {
            d[i] = (detection_t){ (float)(130 - 10 * i) - (float)f * 1.25f, 10, 40, 90, true };
        }
        tracker_update(&tr, &cfg, d, 12, 0.125f);
    }
    CHECK(tracker_report(&tr, &cfg, t) == 8 && t[0].range_m < 21 && t[7].range_m < 91);
}

static void make_mg(uint8_t *f, uint8_t cmd, const uint8_t *p, uint32_t n)
{
    uint8_t s = 0;
    f[0] = 'M'; f[1] = 'G'; f[2] = cmd; f[3] = (uint8_t)(7 + n);
    if (n) memcpy(f + 4, p, n);
    for (uint32_t i = 0; i < 4 + n; i++) s = (uint8_t)(s + f[i]);
    f[4 + n] = s; f[5 + n] = '\r'; f[6 + n] = '\n';
}
static void feed(const uint8_t *p, uint32_t n) { while (n--) mg_rx(*p++, 0); }
static uint32_t send(uint8_t cmd, const uint8_t *p, uint32_t n)
{
    uint8_t f[260];
    make_mg(f, cmd, p, n);
    tx_n = 0;
    feed(f, 7 + n);
    return tx_n;
}
static bool tx_is(const char *hex)
{
    for (uint32_t i = 0; i < tx_n; i++) {
        unsigned v;
        if (sscanf(hex + 2 * i, "%2x", &v) != 1 || v != tx[i]) return false;
    }
    return strlen(hex) == 2 * tx_n;
}

static void test_proto(void)
{
    static const uint8_t mg01[7] = { 0x4D, 0x47, 0x01, 0x07, 0x9C, 0x0D, 0x0A };
    uint8_t big[240], f[300];
    mg_init();
    /* Replies of the stock image, from tools/emu_at32.py */
    send(0x00, NULL, 0);  CHECK(tx_is("415400120001004001070101007000620d0a"));
    send(0x02, NULL, 0);  CHECK(tx_is("41540208009f0d0a"));
    send(0x06, NULL, 0);  CHECK(tx_is("4154060800a30d0a"));
    send(0x07, (const uint8_t[]){ 0, 0x70 }, 2);
    CHECK(tx_is("4154070800a40d0a") && tagm_clears == 1);
    send(0x07, (const uint8_t[]){ 0, 0x71 }, 2);
    CHECK(tx_is("4154070801a50d0a"));
    send(0xAD, NULL, 0);  CHECK(tx_is("4154ad08004a0d0a") && st_exit == 1);
    CHECK(send(0x03, big, 7) == 0 && send(0x55, NULL, 0) == 0);
    boot_calls = 0;
    send(0x01, NULL, 0);
    CHECK(boot_calls == 1 && tx_is("4154010801009f0d0a") == false && tx_n == 8 && tx[2] == 1 && tx[4] == 1);

    /* MG 01 after line noise, after a bad frame, after a cut long frame, in single bytes */
    boot_calls = 0;
    feed((const uint8_t *)"MMGMG\x01", 6);
    feed(mg01, 7);
    for (uint32_t t = 60; t < 70; t++) mg_idle(t);  /* main() calls this each millisecond */
    CHECK(boot_calls == 1);
    memcpy(f, mg01, 7);
    f[4] ^= 1;
    feed(f, 7);
    feed(mg01, 7);
    CHECK(boot_calls == 2);
    memset(big, 0x5A, sizeof big);
    make_mg(f, 0xAE, big, 240);
    feed(f, 100);
    feed(mg01, 7);
    CHECK(boot_calls == 2);                 /* still inside the cut frame */
    for (uint32_t t = 60; t < 120; t++) mg_idle(t);
    CHECK(boot_calls == 3);
    uint8_t st = 0;                         /* interrupt matcher */
    int hits = 0;
    for (int i = 0; i < 200000; i++) hits += mg01_match(&st, (uint8_t)(rand() >> 5));
    st = 0;
    const uint8_t s2[] = { 0x4D, 0x4D, 0x47, 0x01, 0x4D, 0x47, 0x01, 0x07, 0x9C, 0x0D, 0x0A, 0x4D };
    for (uint32_t i = 0; i < sizeof s2; i++) hits += 10 * mg01_match(&st, s2[i]);
    CHECK(hits == 10);
    for (int i = 0; i < 300000; i++) mg_rx((uint8_t)(rand() >> 5), 0);  /* fuzz: sanitizers watch */
    for (uint32_t t = 60; t < 1000; t++) mg_idle(t);

    /* AT 0xAA: a stock report with one target, and the tag slot */
    tx_n = 0;
    at_send_targets(&(target_t){ 54.806434631347656f, 28.040424346923828f }, 1);
    CHECK(tx_n == 88 && tx[3] == 0x58);
    static const uint8_t head[21] = { 0x41, 0x54, 0xaa, 0x58, 0, 0, 0, 0, 0, 1, 0, 0, 0,
                                      0xca, 0x39, 0x5b, 0x42, 0xca, 0x52, 0xe0, 0x41 };
    CHECK(memcmp(tx, head, 21) == 0 && memcmp(tx + 77, "open001", 8) == 0);
    uint8_t s = 0;
    for (int i = 0; i < 85; i++) s = (uint8_t)(s + tx[i]);
    CHECK(tx[85] == s && tx[86] == '\r' && tx[87] == '\n');
}

static void tun(uint8_t *p, uint8_t op, float mag, float cfar)
{
    memset(p, 0, 240);
    tune_pack(&tune, p);
    memset(p + 34, 0, 38);
    p[4] = op;
    put_f32(p + 8, mag);
    put_f32(p + 12, cfar);
    put_u16(p + 32, crc16_ibm(p, 32));
}

/* Send, then read the status byte with MG 0xAC. The AT 0xAE status is always 0. */
static uint8_t tun_status(const uint8_t *p)
{
    CHECK(send(0xAE, p, 240) == 8 && tx_is("4154ae08004b0d0a"));
    CHECK(send(0xAC, NULL, 0) == 247 && tx[2] == 0xAC && tx[3] == 0xF7 && memcmp(tx + 4, "TUN1", 4) == 0);
    CHECK(crc16_ibm(tx + 4, 32) == (tx[36] | tx[37] << 8));
    return tx[8];
}

static void test_tun1(void)
{
    uint8_t p[240], q[240];
    CHECK(crc16_ibm((const uint8_t *)"123456789", 9) == 0xBB3D);
    radar_cfg_t d;
    cfg_defaults(&d);
    tune_init(&tune);
    tun(p, TUN_OP_SET, -3, 15);
    p[76] = 6;
    put_u16(p + 92, crc16_ibm(p + 72, 20));
    memcpy(q, "\x57\x23", 2);               /* the nRF puts two bytes before the payload */
    memcpy(q + 2, p, 238);
    CHECK(tun_status(q) == TUN_SET);
    CHECK(tune.cfg.mag_offset_db == -3 && tune.cfg.cfar_db == 15 && tune.cfg.confirm_hits == 6);
    CHECK(get_f32(tx + 12) == -3 && get_f32(tx + 16) == 15 && get_f32(tx + 52) == d.mag_offset_db);
    CHECK(tun_status(p) == TUN_SET && tune.accepted == 2 && tune.rejected == 0);
    radar_cfg_t keep = tune.cfg;
    p[9] ^= 1;
    CHECK(tun_status(p) == TUN_BAD_CRC);
    const float bad[] = { NAN, INFINITY, -INFINITY, 1e9f, -10.5f, 6.5f };
    for (int i = 0; i < 6; i++) {
        tun(p, TUN_OP_SET, bad[i], 15);
        CHECK(tun_status(p) == TUN_BAD_VALUE);
    }
    tun(p, TUN_OP_SET, 0, 7);
    CHECK(tun_status(p) == TUN_BAD_VALUE);
    tun(p, TUN_OP_SET, 0, 16);
    p[7] = 10;                              /* hold shorter than the nRF needs */
    put_u16(p + 32, crc16_ibm(p, 32));
    CHECK(tun_status(p) == TUN_BAD_VALUE);
    tun(p, 9, 0, 16);
    CHECK(tun_status(p) == TUN_BAD_OP && tune.rejected == 10);
    tun(p, TUN_OP_PAGE, 0, 16);             /* a page request after an error */
    p[5] = PAGE_TRACKS;
    put_u16(p + 32, crc16_ibm(p, 32));
    send(0xAE, p, 240);
    CHECK(tune.page == PAGE_TRACKS && tune.rejected == 10 && tune.status == TUN_BAD_OP);
    tun(p, TUN_OP_READ, 0, 16);
    CHECK(tun_status(p) == TUN_BAD_OP && tune.page == PAGE_CONFIG && tune.rejected == 10);
    memset(p, 0, 240);                      /* not TUN1: nothing changes */
    CHECK(tun_status(p) == TUN_BAD_OP && tune.rejected == 10);
    CHECK(memcmp(&tune.cfg, &keep, sizeof keep) == 0);
    tun(p, TUN_OP_RESET, 0, 0);
    CHECK(tun_status(p) == TUN_RESET);
    CHECK(tune.cfg.mag_offset_db == d.mag_offset_db && tune.cfg.confirm_hits == d.confirm_hits);
}

static void st_req(uint8_t *p, uint32_t frames, float timeout, float r, float v, float level, float tol)
{
    uint8_t c[32];
    uint32_t sum = 0;
    put_u32(c, frames); put_f32(c + 4, timeout); put_f32(c + 8, r); put_f32(c + 12, 5);
    put_f32(c + 16, v); put_f32(c + 20, 5); put_f32(c + 24, level); put_f32(c + 28, tol);
    memset(p, 0, 240);
    for (int i = 0; i < 32; i++) { p[2 * i] = (uint8_t)i; p[2 * i + 1] = c[i]; sum += c[i]; }
    put_u32(p + 64, sum);
}
static uint32_t st_res(uint8_t r[72])
{
    uint8_t o[240];
    uint32_t sum = 0;
    selftest_result(o);
    for (int i = 0; i < 72; i++) {
        int sw = i >= 32 && (i & 1);
        r[o[2 * i + sw]] = o[2 * i + 1 - sw];
        sum += o[2 * i + 1 - sw];
    }
    CHECK(sum == get_u32(o + 144));
    return get_u32(r + 4);
}
static void test_selftest(void)
{
    uint8_t p[240], r[72];
    detection_t d[2] = { { 12, 9, 30, 99, true }, { 31, 0.5f, 30, 96, true } };
    st_req(p, 16, 5000, 30, 0, 98, 6);
    selftest_begin(p);
    CHECK(st_res(r) == 1 && selftest_running());
    for (int i = 0; i < 20; i++) selftest_frame(d, 2, 100);
    CHECK(st_res(r) == 0 && get_u32(r) == 1 && get_u32(r + 8) == 16 && get_u32(r + 12) == 16);
    NEAR(get_f32(r + 24), 1, 1e-5);         /* mean range error */
    NEAR(get_f32(r + 56), 2, 1e-5);         /* mean level error */
    NEAR(get_f32(r + 36), 30, 0);
    selftest_begin(p);
    for (int i = 0; i < 20; i++) selftest_frame(d, 1, 100);
    CHECK(st_res(r) == 0x800 && get_u32(r) == 0 && get_u32(r + 16) == 16);
    st_req(p, 32, 1000, 30, 0, 98, 6);
    selftest_begin(p);
    for (int i = 0; i < 20; i++) selftest_frame(d, 2, 100);
    CHECK(st_res(r) == 0x200);
    const struct { uint32_t f; float t, r, v, l, tol; uint32_t e; } bad[] = {
        { 4, 0, 30, 0, 98, 4, 0x102 }, { 33, 0, 30, 0, 98, 4, 0x101 }, { 16, 500, 30, 0, 98, 4, 0x103 },
        { 16, 0, 4, 0, 98, 4, 0x104 }, { 16, 0, 101, 0, 98, 4, 0x105 }, { 16, 0, 30, 31, 98, 4, 0x109 },
        { 16, 0, 30, 0, 59, 4, 0x10D }, { 16, 0, 30, 0, 101, 4, 0x10E }, { 16, 0, 30, 0, 98, 3, 0x10F },
        { 16, 0, 30, 0, 98, 7, 0x110 }, { 16, 0, NAN, 0, 98, 4, 0x104 },
    };
    for (unsigned i = 0; i < sizeof bad / sizeof *bad; i++) {
        st_req(p, bad[i].f, bad[i].t, bad[i].r, bad[i].v, bad[i].l, bad[i].tol);
        selftest_begin(p);
        CHECK(st_res(r) == bad[i].e && !selftest_running());
    }
    p[0] = 200;                             /* index outside the structure */
    selftest_begin(p);
    CHECK(st_res(r) == 0x2000);
}

static void test_vco(void)
{
    static const struct { uint16_t from, to, dac; } c[] = {     /* results of the stock image */
        { 1713, 1713, 1613 }, { 1713, 1800, 1758 }, { 1713, 1600, 1424 }, { 2000, 2000, 2109 }, { 1713, 2400, 2109 },
    };
    vco_comp_t v;
    for (int i = 0; i < 5; i++) {
        vco_init(&v);
        for (int k = 0; k < 40; k++) vco_sample(&v, k < 6 ? c[i].from : c[i].to);
        NEAR(vco_dac(&v), c[i].dac, 1);
    }
    vco_init(&v);
    for (int k = 0; k < 40; k++) vco_sample(&v, k < 6 ? 1713 : 0);
    NEAR(vco_dac(&v), 0.7 * 4095 / 3.3, 1);    /* open sensor: limited. Stock gives 0 V */
    uint16_t before = vco_dac(&v);
    for (int k = 0; k < 40; k++) vco_sample(&v, 0xFFFF);
    CHECK(vco_dac(&v) == before);
    uint16_t ramp[CHIRP_SAMPLES];
    vco_ramp(ramp);
    CHECK(ramp[0] == 744 && ramp[15] == 1476 && ramp[16] == 1476 && ramp[163] == 744);
    for (uint32_t i = 0; i < CHIRP_SAMPLES; i++) CHECK(ramp[i] >= 744 && ramp[i] <= 1476);
}

int main(void)
{
    static const struct { const char *name; void (*fn)(void); } t[] = {
        { "math", test_math }, { "fft", test_fft }, { "geometry", test_geometry }, { "cfar", test_cfar },
        { "tracker", test_tracker }, { "protocol", test_proto }, { "tun1", test_tun1 },
        { "selftest", test_selftest }, { "vco", test_vco },
    };
    srand(1);
    dsp_init();
    for (unsigned i = 0; i < sizeof t / sizeof *t; i++) {
        int f = s_fail;
        cfg_defaults(&cfg);
        t[i].fn();
        printf("%-9s %s\n", t[i].name, f == s_fail ? "ok" : "FAILED");
    }
    printf("%d checks, %d failures\n", s_checks, s_fail);
    return s_fail != 0;
}
