#ifndef L508_LED_PWM_H
#define L508_LED_PWM_H

#include <stdint.h>

void led_pwm_init(void);
/* compare values 0..1600 (1600 = full on, stock constant 0x640) */
void led_pwm_set_compare(const uint16_t ch[4]);
void led_pwm_set_percent(const uint8_t pct[4]);
void led_pwm_off(void);

#endif /* L508_LED_PWM_H */
