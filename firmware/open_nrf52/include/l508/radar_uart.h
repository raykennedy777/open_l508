#ifndef L508_RADAR_UART_H
#define L508_RADAR_UART_H

#include <stdint.h>

void radar_uart_init(void);
uint16_t radar_uart_read(uint8_t *out, uint16_t max_len);
void radar_uart_send(const uint8_t *data, uint16_t len);
void radar_uart_init_pins(void);

#endif /* L508_RADAR_UART_H */
