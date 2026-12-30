/* VCO control voltages: the chirp ramp (DAC1) and the temperature-compensated bias (DAC2).
 *
 * These voltages set the transmit frequency, so they follow stock exactly:
 *   temperature signal = (V(PB1) - 1.36 V) / 6 mV
 *   bias = 1.30 V + 10 mV per unit of change, changed only in steps larger than 1 unit
 *   bias offset <= +0.40 V. Stock has no lower limit; here it is -0.60 V for a sensor failure.
 * The factory ramp to 2.60 V (4 times the sweep) is not available in this firmware.
 */
#include "radar.h"

#define BIAS_V 1.3f

uint16_t volts_to_dac(float v)
{
    float c = v * (4095.0f / 3.3f);
    return c <= 0.0f ? 0u : (c >= 4095.0f ? 4095u : (uint16_t)c);
}

void vco_ramp(uint16_t out[CHIRP_SAMPLES])
{
    for (uint32_t i = 0; i < CHIRP_SAMPLES; i++) {      /* 16 up (flyback), 148 down (sweep) */
        out[i] = volts_to_dac(i < 16u ? 0.6f + (0.59f / 15.0f) * (float)i
                                      : 1.19f - ((1.19f - 0.6f) / 147.0f) * (float)(i - 16u));
    }
}

void vco_init(vco_comp_t *v) { *v = (vco_comp_t){ 0 }; }

void vco_sample(vco_comp_t *v, uint16_t adc)
{
    if (adc > 4095u) {
        return;                         /* conversion timeout: keep the present bias */
    }
    v->s[v->n++] = adc;
    if (v->n < 6u) {
        return;
    }
    v->n = 0;
    uint32_t sum = 0, lo = 0xFFFFu, hi = 0;
    for (uint32_t i = 0; i < 6u; i++) {
        sum += v->s[i];
        lo = v->s[i] < lo ? v->s[i] : lo;
        hi = v->s[i] > hi ? v->s[i] : hi;
    }
    float volts = (float)((sum - lo - hi) >> 2) * (3.3f / 4095.0f);
    float t = (volts - 1.36f) * (1.0f / 0.006f);
    if (!v->have_ref) {                 /* near the nominal 1.38 V: no correction at start */
        v->have_ref = true;
        v->ref = fm_abs(volts - 1.38f) <= 0.1f ? t : 1.38f;
    }
    float dt = t - v->ref;
    if (fm_abs(dt) > 1.0f) {
        float o = v->offset_v + 0.01f * dt;
        v->offset_v = o > 0.4f ? 0.4f : (o < -0.6f ? -0.6f : o);
        v->ref = t;
    }
}

uint16_t vco_dac(const vco_comp_t *v) { return volts_to_dac(BIAS_V + v->offset_v); }
