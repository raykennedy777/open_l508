/* UART5 protocol to the nRF52832: MG frames in, AT frames out. */
#ifndef MG_PROTO_H
#define MG_PROTO_H
#include "radar.h"

/* Exact MG 01 frame: 4D 47 01 07 9C 0D 0A. Returns true on its last byte.
 * The UART interrupt calls this for each byte, so recovery does not depend on main(). */
bool mg01_match(uint8_t *state, uint8_t byte);

void mg_init(void);
void mg_rx(uint8_t byte, uint32_t now_ms);
void mg_idle(uint32_t now_ms);          /* call when the RX ring is empty */
void at_send_targets(const target_t *t, uint32_t n);

/* The application supplies these functions */
void plat_uart_write(const uint8_t *p, uint32_t n);
bool plat_enter_bootloader(void);       /* does not return if the TAGM write is good */
void plat_clear_tagm(void);
void plat_selftest_enter(const uint8_t req[240]);
void plat_selftest_exit(void);
void plat_tune(const uint8_t p[240]);
void plat_readback(uint8_t out[240]);
#endif
