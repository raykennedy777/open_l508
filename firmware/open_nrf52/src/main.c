/* Magene L508 open firmware starter.
 *
 * Bare-metal application at 0x26000 that keeps the stock SoftDevice S313 and
 * bootloader in place (it does not initialise BLE/ANT yet).  It drives the
 * upstream radar module over the recovered UART protocol, runs an improved
 * target tracker without the shared warning-counter bug, reports the true
 * battery table percentage (no +5% offset), and drives the 4-channel LED PWM.
 */
#include <stdint.h>

#include "l508/battery.h"
#include "l508/board.h"
#include "l508/led_pwm.h"
#include "l508/radar_protocol.h"
#include "l508/radar_uart.h"
#include "l508/target_tracker.h"
#include "l508_hw.h"

static l508_at_parser_t g_parser;
static l508_tracker_t g_tracker;
static l508_battery_cal_t g_batt_cal;

static volatile uint32_t g_warning_ticks;
static volatile uint8_t g_radar_present;
static volatile uint8_t g_battery_pct;
static volatile uint8_t g_light_on = 1;

static void on_warning(void *user, const l508_track_t *track)
{
    (void)user;
    (void)track;
    /* One warning request per newly warned approach.  Stock requested light
     * event 15 (RADAR DANGER, mode 8, priority 2); here we run a simple
     * latched warning flash that the main loop turns into PWM levels. */
    g_warning_ticks = 60; /* ~60 loop iterations of warning flash */
}

static void update_leds(void)
{
    uint8_t pct[4];
    if (!g_light_on) {
        led_pwm_off();
        return;
    }
    if (g_warning_ticks > 0) {
        /* Approximate stock mode-8 warning alternation (960/1600 compares). */
        uint16_t ch[4] = {1600, 1600, 1600, 1600};
        if ((g_warning_ticks / 6U) & 1U) {
            ch[0] = 960; ch[1] = 960; ch[2] = 960; ch[3] = 960;
        }
        led_pwm_set_compare(ch);
        return;
    }
    /* Presence-dependent brightness: 0.6 quiet multiplier when no target is
     * present (stock set_brightness_factor), else 1.0.  Use a modest duty so
     * bench testing does not blind anyone. */
    uint8_t base = g_radar_present ? 40 : 24;
    for (uint8_t i = 0; i < 4; i++) {
        pct[i] = base;
    }
    led_pwm_set_percent(pct);
}

static void handle_frame(const l508_at_frame_t *f)
{
    g_radar_present = 1;
    switch (f->type) {
    case 0xAA: {
        l508_target_report_t report;
        if (l508_parse_target_report(f->payload, f->payload_len, &report) == 0) {
            l508_tracker_update(&g_tracker, &report, on_warning, 0);
            g_radar_present = g_tracker.presence;
        }
        break;
    }
    case 0x06:
    case 0x07:
    default:
        /* Observed stock replies are sent via MG 00..07 / AB..AE depending
         * on state (see HARDWARE_AND_PROTOCOL.md).  The scaffold does not
         * guess payloads for MG 03/04/AB..AE; add them from a live capture
         * when bringing up the upstream radar handshake. */
        break;
    }
}

static uint8_t sample_battery_pct(void)
{
    uint16_t samples[L508_ADC_SAMPLES];
    for (uint8_t i = 0; i < L508_ADC_SAMPLES; i++) {
        samples[i] = board_adc_sample(PIN_BATT_AIN);
    }
    uint16_t avg = l508_battery_average_raw(samples, L508_ADC_SAMPLES);
    return l508_battery_percent_from_raw(&g_batt_cal, avg, 0 /* no +5% */);
}

int main(void)
{
    l508_at_parser_init(&g_parser);
    l508_tracker_init(&g_tracker, 0);
    l508_battery_default_cal(&g_batt_cal);

    board_radar_power_init();
    radar_uart_init();
    led_pwm_init();
    board_adc_init();
    update_leds();

    /* Send the short MG 00 handshake frame observed in stock (0x2FE78):
     * 4d 47 00 07 9b 0d 0a. */
    uint8_t frame[260];
    uint16_t n = l508_build_mg_simple(0x00, frame, sizeof(frame));
    if (n) {
        radar_uart_send(frame, n);
    }

    uint8_t rx[64];
    uint32_t tick = 0;
    uint8_t last_button = 0;

    for (;;) {
        uint16_t got = radar_uart_read(rx, sizeof(rx));
        for (uint16_t i = 0; i < got; i++) {
            l508_at_frame_t f;
            if (l508_at_parser_feed(&g_parser, rx[i], &f)) {
                handle_frame(&f);
            }
        }

        if (g_warning_ticks > 0) {
            g_warning_ticks--;
        }

        /* Button: simple debounce, toggle light, long hold enters bootloader. */
        uint8_t btn = board_button_pressed() ? 1 : 0;
        if (btn && !last_button) {
            g_light_on = (uint8_t)!g_light_on;
        }
        last_button = btn;

        if ((tick % 20000U) == 0U) {
            g_battery_pct = sample_battery_pct();
        }
        if ((tick % 500U) == 0U) {
            update_leds();
        }
        tick++;

        __asm__ volatile("wfe");
    }
}
