#include "l508/board.h"

#include "l508_hw.h"

void board_delay(uint32_t loops)
{
    for (volatile uint32_t i = 0; i < loops; i++) {
        __asm__ volatile("nop");
    }
}

void board_radar_power_init(void)
{
    /* Stock 0x2E66C/0x2E9A4: PIN_CNF[11]=3 (output, input connected),
     * drive low briefly, then high (radar enabled, reset released). */
    GPIO_PIN_CNF(PIN_RADAR_CTRL) = 3;
    GPIO_OUTCLR = (1UL << PIN_RADAR_CTRL);
    board_delay(64000); /* ~64 ms at 1 MHz-ish loop; tune with DWT if needed */
    GPIO_OUTSET = (1UL << PIN_RADAR_CTRL);
}

bool board_button_pressed(void)
{
    /* Active-low button on P0.20 (stock reads GPIO IN bit 20). */
    GPIO_PIN_CNF(PIN_BUTTON) = 0; /* input, no pull */
    return (GPIO_IN & (1UL << PIN_BUTTON)) == 0;
}

void board_adc_init(void)
{
    SAADC_ENABLE = 0;
    SAADC_RESOLUTION = 2;     /* 12-bit */
    SAADC_OVERSAMPLE = 0;
    /* CONFIG: gain 1/4 (2 << 8), internal 0.6 V ref (0 << 12), TACQ 10 us (3 << 16) */
    SAADC_CH0_CONFIG = (2UL << 8) | (3UL << 16);
    SAADC_CH0_PSELN = 0;      /* single-ended */
    SAADC_ENABLE = 1;
}

static volatile uint16_t adc_result;

uint16_t board_adc_sample(uint8_t pselp)
{
    SAADC_CH0_PSELP = pselp;
    SAADC_RESULT_PTR = (uint32_t)(uintptr_t)&adc_result;
    SAADC_RESULT_MAXCNT = 1;
    SAADC_EVENTS_END = 0;
    SAADC_TASKS_START = 1;
    SAADC_TASKS_SAMPLE = 1;
    while (SAADC_EVENTS_END == 0) {
        /* spin; add a timeout in production */
    }
    SAADC_EVENTS_END = 0;
    SAADC_TASKS_STOP = 1;
    return adc_result;
}

void board_enter_bootloader(void)
{
    /* Stock 0x2A154 sets GPREGRET0 = 0xB1 with sd_power_gpregret_clr/set
     * (SVC 0x3D/0x3C) then resets.  This bare-metal scaffold does not enable
     * the SoftDevice, so write GPREGRET directly.  If you add SoftDevice
     * support, use the SVCs instead (SoftDevice blocks direct writes). */
    POWER_GPREGRET = 0xB1;
    __asm__ volatile("dsb" ::: "memory");
    SCB_AIRCR = 0x05FA0004UL; /* SYSRESETREQ */
    while (1) {
        __asm__ volatile("nop");
    }
}
