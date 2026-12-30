/* Small float32 maths. No libm and no double. */
#include "radar.h"

/* Mantissa in [sqrt(1/2), sqrt(2)), then the atanh series. Error below 2e-6. */
float fm_log2(float x)
{
    fbits_t b;
    b.f = x;
    int32_t e = (b.i - 0x3F3504F3) >> 23;
    b.i -= (int32_t)((uint32_t)e << 23);
    float s = (b.f - 1.0f) / (b.f + 1.0f);
    float s2 = s * s;
    float t = s * (2.0f + s2 * (0.66666667f + s2 * (0.4f + s2 * 0.28571429f)));
    return (float)e + t * 1.44269504f;
}

float fm_exp2(float x)
{
    if (x < -126.0f) {
        return 0.0f;
    }
    if (x > 127.0f) {
        x = 127.0f;
    }
    int32_t n = (int32_t)(x + (x < 0.0f ? -0.5f : 0.5f));
    float r = (x - (float)n) * 0.69314718f;
    float p = 1.0f + r * (1.0f + r * (0.5f + r * (0.16666667f + r * (0.041666667f
              + r * (0.0083333333f + r * 0.0013888889f)))));
    fbits_t b;
    b.f = p;
    b.i += (int32_t)((uint32_t)n << 23);
    return b.f;
}

float fm_db_power(float p) { return 3.01029996f * fm_log2(p); }
float fm_from_db(float db) { return fm_exp2(db * 0.33219281f); }

float fm_sin_2pi(float turns)
{
    if (turns >= 0.5f) {
        return -fm_sin_2pi(turns - 0.5f);
    }
    if (turns > 0.25f) {
        turns = 0.5f - turns;
    }
    float x = turns * 6.28318531f;
    float x2 = x * x;
    return x * (1.0f + x2 * (-1.6666667e-1f + x2 * (8.3333333e-3f + x2 * (-1.9841270e-4f
           + x2 * (2.7557319e-6f - x2 * 2.5052108e-8f)))));
}
