/* Range-Doppler processing and CFAR detection.
 *
 * One 64 KB buffer holds the whole frame:
 *   capture : raw u16 samples in the upper 32 KB, 256 bytes per chirp
 *   range   : cell[chirp][range] complex. Pair m writes 1024*m..1024*(m+1), always below the raw
 *             data of pair m+1 (32768 + 512*(m+1)), so the transform is in place
 *   Doppler : cell[doppler][range].re = |X|^2
 * The magnitude scale is the raw Hann transform: a tone of A ADC counts gives 2048*A. This is
 * the scale of the stock magnitude table.
 */
#include "radar.h"

typedef struct { float re, im; } cpx_t;
static union {
    cpx_t cell[FFT_N][RANGE_BINS];
    struct { uint16_t unused[CHIRPS][FFT_N], raw[CHIRPS][FFT_N]; } cap;
} s_buf;
static float s_tmp[2u * FFT_N];
static float s_floor_db[RANGE_BINS];

/* Start magnitude in dB at each 10 m. Values agree with the measured stock table
 * to 0.5 dB below 140 m and to 2.1 dB above. */
static const float k_floor_db[16] = {
    61.1f, 77.6f, 80.1f, 78.8f, 77.6f, 76.2f, 73.7f, 70.8f,
    68.3f, 66.0f, 62.8f, 58.5f, 54.9f, 54.0f, 53.2f, 42.7f,
};

float dsp_floor_db(float r)
{
    float x = r * 0.1f;
    if (x >= 15.0f) {
        return k_floor_db[15];
    }
    uint32_t i = x > 0.0f ? (uint32_t)x : 0u;
    float f = x > 0.0f ? x - (float)i : 0.0f;
    float v = k_floor_db[i] + f * (k_floor_db[i + 1u] - k_floor_db[i]);
    return i == 0u ? v + 10.4f * f * (1.0f - f) : v;    /* the measured curve is convex below 10 m */
}

void dsp_init(void)
{
    fft_init();
    for (uint32_t r = 0; r < RANGE_BINS; r++) {
        s_floor_db[r] = dsp_floor_db((float)r * RANGE_BIN_M);
    }
}

uint16_t *dsp_chirp_slot(uint32_t chirp) { return s_buf.cap.raw[chirp & (CHIRPS - 1u)]; }
float dsp_cell_power(uint32_t r, uint32_t d) { return s_buf.cell[d][r].re; }

/* Two real chirps go through one complex FFT, then their spectra are separated. */
static void range_pass(dsp_diag_t *diag)
{
    const float *w = fft_hann();
    uint32_t total = 0, lo = 0xFFFFu, hi = 0, clip = 0;
    for (uint32_t c = 0; c < CHIRPS; c += 2u) {
        const uint16_t *a = s_buf.cap.raw[c], *b = s_buf.cap.raw[c + 1u];
        uint32_t sa = 0, sb = 0;
        for (uint32_t i = 0; i < FFT_N; i++) {
            sa += a[i];
            sb += b[i];
        }
        total += sa + sb;
        if (diag) {
            for (uint32_t i = 0; i < 2u * FFT_N; i++) {     /* a and b are adjacent */
                uint32_t v = s_buf.cap.raw[c + i / FFT_N][i % FFT_N];
                lo = v < lo ? v : lo;
                hi = v > hi ? v : hi;
                clip += (v == 0u || v >= 4095u);
            }
        }
        float ma = (float)sa / (float)FFT_N, mb = (float)sb / (float)FFT_N;
        for (uint32_t i = 0; i < FFT_N; i++) {
            s_tmp[2u * i] = ((float)a[i] - ma) * w[i];
            s_tmp[2u * i + 1u] = ((float)b[i] - mb) * w[i];
        }
        fft128(s_tmp);
        cpx_t *pa = s_buf.cell[c], *pb = s_buf.cell[c + 1u];
        for (uint32_t k = 0; k < RANGE_BINS; k++) {
            uint32_t n = (FFT_N - k) & (FFT_N - 1u);
            float xr = s_tmp[2u * k], xi = s_tmp[2u * k + 1u];
            float yr = s_tmp[2u * n], yi = s_tmp[2u * n + 1u];
            pa[k].re = 0.5f * (xr + yr);
            pa[k].im = 0.5f * (xi - yi);
            pb[k].re = 0.5f * (xi + yi);
            pb[k].im = 0.5f * (yr - xr);
        }
    }
    if (diag) {
        diag->adc_min = (uint16_t)lo;
        diag->adc_max = (uint16_t)hi;
        diag->adc_clipped = (uint16_t)clip;
        diag->adc_mean = (float)total / (float)(CHIRPS * FFT_N);
    }
}

static void doppler_pass(void)
{
    const float *w = fft_hann();
    for (uint32_t r = 0; r < RANGE_BINS; r++) {
        for (uint32_t c = 0; c < CHIRPS; c++) {
            s_tmp[2u * c] = s_buf.cell[c][r].re * w[c];
            s_tmp[2u * c + 1u] = s_buf.cell[c][r].im * w[c];
        }
        fft128(s_tmp);
        for (uint32_t d = 0; d < FFT_N; d++) {
            s_buf.cell[d][r].re = s_tmp[2u * d] * s_tmp[2u * d] + s_tmp[2u * d + 1u] * s_tmp[2u * d + 1u];
        }
    }
}

/* Mean noise power around one cell, from 12 training cells on each side in Doppler. */
#define GUARD 3u
#define TRAIN 12u
static float cfar_noise(uint32_t r, uint32_t d, uint8_t mode)
{
    float v[2u * TRAIN];
    float sum = 0.0f;
    uint32_t n = 0;
    for (uint32_t i = GUARD + 1u; i <= GUARD + TRAIN; i++) {
        for (uint32_t side = 0; side < 2u; side++) {
            float p = dsp_cell_power(r, (side ? d + i : d + FFT_N - i) & (FFT_N - 1u));
            sum += p;
            uint32_t j = n++;
            if (mode == CFAR_OS) {
                for (; j > 0u && v[j - 1u] > p; j--) {
                    v[j] = v[j - 1u];
                }
                v[j] = p;
            }
        }
    }
    /* The 18th of 24 exponential values has the mean 1.327 times the noise power. */
    float noise = mode == CFAR_OS ? v[17] * (1.0f / 1.327f) : sum / (float)(2u * TRAIN);
    return noise > 1.0f ? noise : 1.0f;
}

static bool is_peak(uint32_t r, uint32_t d, float p)
{
    for (uint32_t i = 0; i < 9u; i++) {
        uint32_t rr = r + i / 3u - 1u, dd = (d + i % 3u + FFT_N - 1u) & (FFT_N - 1u);
        float q = dsp_cell_power(rr, dd);
        if (i < 4u ? q >= p : (i > 4u && q > p)) {
            return false;
        }
    }
    return true;
}

/* Offset of a parabola through three log values, from -0.5 to 0.5. */
static float interp(float l, float m, float h)
{
    float a = fm_log2(l + 1.0f), b = fm_log2(m + 1.0f), c = fm_log2(h + 1.0f);
    float den = a - 2.0f * b + c;
    float o = den < -1e-6f ? 0.5f * (a - c) / den : 0.0f;
    return o > 0.5f ? 0.5f : (o < -0.5f ? -0.5f : o);
}

typedef struct { float p, noise; uint8_t r, d; } peak_t;

/* Keep the strongest MAX_DETS peaks, sorted by power. */
static uint32_t insert_peak(peak_t *pk, uint32_t n, const peak_t *x)
{
    if (n == MAX_DETS) {
        if (x->p <= pk[n - 1u].p) {
            return n;
        }
        n--;
    }
    uint32_t j = n;
    for (; j > 0u && pk[j - 1u].p < x->p; j--) {
        pk[j] = pk[j - 1u];
    }
    pk[j] = *x;
    return n + 1u;
}

static uint32_t bin_gap(uint32_t a, uint32_t b, uint32_t mod)
{
    uint32_t g = a > b ? a - b : b - a;
    return (mod && g > mod / 2u) ? mod - g : g;
}

/* A weaker peak goes away if it is part of a stronger one: the same cluster, or a window
 * sidelobe in the same row or column more than 30 dB below. */
static bool absorbed(const peak_t *weak, const peak_t *strong)
{
    uint32_t gr = bin_gap(weak->r, strong->r, 0), gd = bin_gap(weak->d, strong->d, FFT_N);
    return (gr <= 2u && gd <= 2u) || ((gr <= 2u || gd <= 2u) && weak->p < strong->p * 1e-3f);
}

static uint8_t half_db(float p)
{
    float x = 2.0f * fm_db_power(p + 1.0f) + 0.5f;
    return x > 255.0f ? 255u : (uint8_t)x;
}

static void fill_diag(dsp_diag_t *g)
{
    for (uint32_t r = 0; r < RANGE_BINS; r++) {
        float best = 0.0f, sum = 0.0f;
        for (uint32_t d = 0; d < FFT_N; d++) {
            float p = dsp_cell_power(r, d);
            sum += fm_log2(p + 1.0f);
            if (p > best) {
                best = p;
                g->peak_dopp[r] = (uint8_t)d;
            }
        }
        /* The log mean of exponential noise is 0.833 octave below its mean. Targets move it little. */
        g->noise_hdb[r] = half_db(fm_exp2(sum / (float)FFT_N + 0.833f));
        g->peak_hdb[r] = half_db(best);
    }
}

uint32_t dsp_process(const radar_cfg_t *cfg, bool full_doppler, detection_t *out, dsp_diag_t *diag)
{
    range_pass(diag);
    doppler_pass();
    if (diag) {
        fill_diag(diag);
    }

    /* Doppler bin = -closing / 0.49. Normal mode looks at -1.5 .. +30.4 m/s closing. */
    int32_t first = full_doppler ? -63 : -3, last = 62;
    float thr = fm_from_db(cfg->cfar_db);
    peak_t pk[MAX_DETS];
    uint32_t n = 0;
    for (uint32_t r = 1; r < RANGE_BINS - 1u; r++) {
        /* A live track may continue 6 dB below the start level. */
        float gate = full_doppler ? 1.0f : fm_from_db(s_floor_db[r] + cfg->mag_offset_db - 6.0f);
        for (int32_t c = first; c <= last; c++) {
            uint32_t d = (uint32_t)(-c) & (FFT_N - 1u);
            float p = dsp_cell_power(r, d);
            if (p < gate || !is_peak(r, d, p)) {
                continue;
            }
            peak_t x = { p, cfar_noise(r, d, cfg->cfar_mode), (uint8_t)r, (uint8_t)d };
            if (p >= x.noise * thr) {
                n = insert_peak(pk, n, &x);
            }
        }
    }

    uint32_t m = 0;
    for (uint32_t i = 0; i < n; i++) {
        bool drop = false;
        for (uint32_t j = 0; j < i && !drop; j++) {
            drop = absorbed(&pk[i], &pk[j]);
        }
        if (drop) {
            continue;
        }
        uint32_t r = pk[i].r, d = pk[i].d;
        float fr = (float)r + interp(dsp_cell_power(r - 1u, d), pk[i].p, dsp_cell_power(r + 1u, d));
        float fd = (float)(d < FFT_N / 2u ? (int32_t)d : (int32_t)d - (int32_t)FFT_N)
                 + interp(dsp_cell_power(r, (d - 1u) & (FFT_N - 1u)), pk[i].p,
                          dsp_cell_power(r, (d + 1u) & (FFT_N - 1u)));
        detection_t *o = &out[m++];
        o->range_m = fr * RANGE_BIN_M;
        o->closing_mps = -fd * VEL_BIN_MPS;
        o->mag_db = fm_db_power(pk[i].p);
        o->snr_db = o->mag_db - fm_db_power(pk[i].noise);
        o->strong = o->mag_db >= dsp_floor_db(o->range_m) + cfg->mag_offset_db;
    }
    return m;
}
