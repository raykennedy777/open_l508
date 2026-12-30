#ifndef L508_BATTERY_H
#define L508_BATTERY_H

#include <stdint.h>

/* Default conversion: nRF SAADC 12-bit, 0.6 V internal ref, gain 1/4
 * (full scale 2.4 V) and the board's external divider x4 gives
 * 2.4 / 4095 * 4 = 0.002344 V/LSB.  Calibrate against a bench supply before
 * relying on displayed percentage. */
#define L508_ADC_VOLTS_PER_LSB 0.002344f
#define L508_ADC_SAMPLES 5

typedef struct {
    float volts_per_lsb;
} l508_battery_cal_t;

void l508_battery_default_cal(l508_battery_cal_t *cal);

/* Stock 0.116 applies a +5 percentage-point offset when reporting results
 * >=5%.  This open implementation reports the true table value; pass
 * stock_offset != 0 only if you explicitly want the old behaviour. */
uint8_t l508_battery_percent_from_volts(float volts, int stock_offset);
uint8_t l508_battery_percent_from_raw(const l508_battery_cal_t *cal,
                                      uint16_t raw, int stock_offset);

/* Average N raw samples as (sum + N/2) / N (stock used (sum + 3) / 5). */
uint16_t l508_battery_average_raw(const uint16_t *samples, uint8_t n);

#endif /* L508_BATTERY_H */
