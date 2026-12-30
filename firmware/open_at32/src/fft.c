/* In-place radix-2 decimation-in-time FFT, 128 complex float32 values. */
#include "radar.h"

static float s_cos[FFT_N / 2], s_sin[FFT_N / 2], s_hann[FFT_N];

void fft_init(void)
{
    for (uint32_t i = 0; i < FFT_N / 2u; i++) {
        float t = (float)i / (float)FFT_N;
        s_cos[i] = fm_sin_2pi(t + 0.25f);
        s_sin[i] = -fm_sin_2pi(t);
    }
    for (uint32_t i = 0; i < FFT_N; i++) {      /* periodic Hann: sum = 64 */
        s_hann[i] = 0.5f - 0.5f * fm_sin_2pi((float)((i + FFT_N / 4u) % FFT_N) / (float)FFT_N);
    }
}

const float *fft_hann(void) { return s_hann; }

void fft128(float *x)
{
    for (uint32_t i = 1, j = 0; i < FFT_N; i++) {       /* bit reversal */
        uint32_t bit = FFT_N >> 1;
        for (; j & bit; bit >>= 1) {
            j ^= bit;
        }
        j |= bit;
        if (i < j) {
            float r = x[2 * i], q = x[2 * i + 1];
            x[2 * i] = x[2 * j];
            x[2 * i + 1] = x[2 * j + 1];
            x[2 * j] = r;
            x[2 * j + 1] = q;
        }
    }
    for (float *p = x, *end = x + 2u * FFT_N; p < end; p += 8) {  /* stages 1 and 2, no products */
        float ar = p[0] + p[2], ai = p[1] + p[3], br = p[0] - p[2], bi = p[1] - p[3];
        float cr = p[4] + p[6], ci = p[5] + p[7], dr = p[4] - p[6], di = p[5] - p[7];
        p[0] = ar + cr; p[1] = ai + ci;
        p[4] = ar - cr; p[5] = ai - ci;
        p[2] = br + di; p[3] = bi - dr;
        p[6] = br - di; p[7] = bi + dr;
    }
    for (uint32_t half = 4; half < FFT_N; half *= 2u) {
        uint32_t step = FFT_N / (2u * half);
        for (uint32_t k = 0; k < half; k++) {
            float wr = s_cos[k * step], wi = s_sin[k * step];
            for (uint32_t i = k; i < FFT_N; i += 2u * half) {
                float *a = &x[2u * i], *b = &x[2u * (i + half)];
                float tr = b[0] * wr - b[1] * wi, ti = b[0] * wi + b[1] * wr;
                b[0] = a[0] - tr;
                b[1] = a[1] - ti;
                a[0] += tr;
                a[1] += ti;
            }
        }
    }
}
