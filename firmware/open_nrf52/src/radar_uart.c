#include "l508/radar_uart.h"

#include "l508_hw.h"

#define RX_DMA_SIZE 64
#define TX_DMA_SIZE 260

static uint8_t rx_dma[RX_DMA_SIZE];
static uint8_t tx_dma[TX_DMA_SIZE];

void radar_uart_init_pins(void)
{
    /* Stock 0x2EE80 sets both UART pins to PIN_CNF=2 (input connected);
     * UARTE drives TXD when enabled. */
    GPIO_PIN_CNF(PIN_UART_TX) = 2;
    GPIO_PIN_CNF(PIN_UART_RX) = 2;
}

void radar_uart_init(void)
{
    radar_uart_init_pins();
    UARTE_ENABLE = 0;
    UARTE_PSELTXD = PIN_UART_TX;
    UARTE_PSELRXD = PIN_UART_RX;
    UARTE_BAUDRATE = 0x01D7E000UL; /* 115200 baud */
    UARTE_CONFIG = 0;              /* 8N1, no flow control */
    UARTE_EVENTS_ENDRX = 0;
    UARTE_EVENTS_ERROR = 0;
    UARTE_RXD_PTR = (uint32_t)(uintptr_t)rx_dma;
    UARTE_RXD_MAXCNT = RX_DMA_SIZE;
    UARTE_ENABLE = 8; /* UARTE enable value */
    UARTE_TASKS_STARTRX = 1;
}

uint16_t radar_uart_read(uint8_t *out, uint16_t max_len)
{
    if (UARTE_EVENTS_ERROR) {
        UARTE_EVENTS_ERROR = 0;
        UARTE_TASKS_STOPRX = 1;
        UARTE_EVENTS_ENDRX = 0;
        UARTE_RXD_PTR = (uint32_t)(uintptr_t)rx_dma;
        UARTE_RXD_MAXCNT = RX_DMA_SIZE;
        UARTE_TASKS_STARTRX = 1;
        return 0;
    }
    if (!UARTE_EVENTS_ENDRX) {
        return 0;
    }
    UARTE_EVENTS_ENDRX = 0;
    uint16_t n = (uint16_t)UARTE_RXD_AMOUNT;
    if (n > RX_DMA_SIZE) {
        n = RX_DMA_SIZE;
    }
    if (n > max_len) {
        n = max_len;
    }
    for (uint16_t i = 0; i < n; i++) {
        out[i] = rx_dma[i];
    }
    /* Restart EasyDMA RX for the next chunk. Bytes past max_len would be
     * dropped; callers always pass at least RX_DMA_SIZE. */
    UARTE_RXD_PTR = (uint32_t)(uintptr_t)rx_dma;
    UARTE_RXD_MAXCNT = RX_DMA_SIZE;
    UARTE_TASKS_STARTRX = 1;
    return n;
}

void radar_uart_send(const uint8_t *data, uint16_t len)
{
    if (len == 0 || len > TX_DMA_SIZE) {
        return;
    }
    for (uint16_t i = 0; i < len; i++) {
        tx_dma[i] = data[i];
    }
    UARTE_EVENTS_ENDTX = 0;
    UARTE_TXD_PTR = (uint32_t)(uintptr_t)tx_dma;
    UARTE_TXD_MAXCNT = len;
    UARTE_TASKS_STARTTX = 1;
    while (UARTE_EVENTS_ENDTX == 0) {
        /* spin */
    }
    UARTE_EVENTS_ENDTX = 0;
    UARTE_TASKS_STOPTX = 1;
}
