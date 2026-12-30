#include "l508/led_pwm.h"

#include "l508_hw.h"

/* Stock uses compare values 0x640=1600; keep the same countertop so
 * mode/warning constants can be reused directly. */
#define LED_PWM_MAX 1600U

static uint16_t seq_values[4];

void led_pwm_init(void)
{
    for (uint8_t i = 0; i < 4; i++) {
        seq_values[i] = 0;
        GPIO_PIN_CNF(PIN_LED0 + i) = 1; /* output, initially low */
    }
    GPIO_OUTCLR = (0xFUL << PIN_LED0);

    PWM_ENABLE = 0;
    PWM_MODE = 0;        /* up counter */
    PWM_COUNTERTOP = LED_PWM_MAX;
    PWM_PRESCALER = 0;   /* 16 MHz -> 10 kHz at countertop 1600 */
    PWM_DECODER = 0;     /* common load of 4 compare values */
    PWM_LOOP = 1;        /* repeat sequence 0 */
    PWM_PSEL_OUT0 = PIN_LED0;
    PWM_PSEL_OUT1 = PIN_LED1;
    PWM_PSEL_OUT2 = PIN_LED2;
    PWM_PSEL_OUT3 = PIN_LED3;
    PWM_SEQ0_PTR = (uint32_t)(uintptr_t)seq_values;
    PWM_SEQ0_CNT = 4;
    PWM_SEQ0_REFRESH = 0;
    PWM_SEQ0_ENDDELAY = 0;
    PWM_ENABLE = 1;
    PWM_TASKS_SEQSTART0 = 1;
}

void led_pwm_set_compare(const uint16_t ch[4])
{
    for (uint8_t i = 0; i < 4; i++) {
        seq_values[i] = ch[i] > LED_PWM_MAX ? LED_PWM_MAX : ch[i];
    }
    /* Re-trigger so new compare values load even if the sequence is idle. */
    PWM_TASKS_SEQSTART0 = 1;
}

void led_pwm_set_percent(const uint8_t pct[4])
{
    uint16_t ch[4];
    for (uint8_t i = 0; i < 4; i++) {
        uint8_t p = pct[i] > 100 ? 100 : pct[i];
        ch[i] = (uint16_t)(((uint32_t)p * LED_PWM_MAX) / 100U);
    }
    led_pwm_set_compare(ch);
}

void led_pwm_off(void)
{
    uint16_t ch[4] = {0, 0, 0, 0};
    led_pwm_set_compare(ch);
}
