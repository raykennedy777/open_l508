#ifndef L508_BOARD_H
#define L508_BOARD_H

#include <stdbool.h>
#include <stdint.h>

void board_delay(uint32_t loops);
void board_radar_power_init(void);
bool board_button_pressed(void);
void board_adc_init(void);
uint16_t board_adc_sample(uint8_t pselp);
void board_enter_bootloader(void) __attribute__((noreturn));

#endif /* L508_BOARD_H */
