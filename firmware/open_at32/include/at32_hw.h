#ifndef AT32_HW_H
#define AT32_HW_H
#include "radar.h"

void hw_clock_init(void);               /* 240 MHz, SysTick 1 ms */
void hw_uart_init(void);                /* UART5 on PB9 (TX) and PB8 (RX), 115200 */
void hw_radar_init(void);               /* GPIO, DAC, ADC1, ADC2, TMR8, DMA clocks */
uint32_t hw_ms(void);
uint32_t hw_us(void);
void hw_wfi(void);
void hw_kick(void);                     /* main loop is alive */
bool hw_uart_get(uint8_t *b);
uint32_t hw_uart_errors(void);
void hw_uart_write(const uint8_t *p, uint32_t n);

void hw_rf_off(void);
void hw_rf_warmup(uint16_t dac2);       /* PB5 on, PB4 off */
uint16_t hw_temp_adc(void);             /* one ADC2 conversion, 0xFFFF on timeout */
bool hw_capture(uint16_t dac2);         /* PB4 on, 128 chirps, then RF off */

void hw_idle_clock(bool slow);          /* AHB / 2 only if IDLE_AHB_DIV2 is 1 */
bool hw_recovery_enter(void);           /* write TAGM, then reset. Returns false on failure */
void hw_tagm_clear(void);
#endif
