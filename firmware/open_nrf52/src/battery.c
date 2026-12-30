#include "l508/battery.h"

#include "l508/battery_table.h"

void l508_battery_default_cal(l508_battery_cal_t *cal)
{
    cal->volts_per_lsb = L508_ADC_VOLTS_PER_LSB;
}

uint8_t l508_battery_percent_from_volts(float volts, int stock_offset)
{
    uint8_t pct = 0;
    for (uint8_t i = 0; i < L508_BATTERY_TABLE_LEN; i++) {
        if (volts >= l508_battery_thresholds_v[i]) {
            pct = (uint8_t)(100 - i);
            break;
        }
    }
    if (stock_offset && pct >= 5) {
        uint16_t adj = (uint16_t)pct + 5;
        pct = adj > 100 ? 100 : (uint8_t)adj;
    }
    return pct;
}

uint8_t l508_battery_percent_from_raw(const l508_battery_cal_t *cal,
                                      uint16_t raw, int stock_offset)
{
    float v = (float)raw * (cal ? cal->volts_per_lsb : L508_ADC_VOLTS_PER_LSB);
    return l508_battery_percent_from_volts(v, stock_offset);
}

uint16_t l508_battery_average_raw(const uint16_t *samples, uint8_t n)
{
    uint32_t sum = 0;
    if (n == 0) {
        return 0;
    }
    for (uint8_t i = 0; i < n; i++) {
        sum += samples[i];
    }
    if (sum >= 0xFFFFFFFFu - (n / 2)) {
        return 0xFFFF; /* saturate extremely unlikely overflow */
    }
    return (uint16_t)((sum + (n / 2)) / n);
}
