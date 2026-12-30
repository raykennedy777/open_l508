/* AT32F403A hardware. Register values and their order come from a register trace of stock
 * image 0.112. tests/test_emu_open_at32.py compares the two images again on each run. */
#include "at32_hw.h"
#include "at32_regs.h"
#include "mg_proto.h"

#ifndef IDLE_AHB_DIV2
#define IDLE_AHB_DIV2 0
#endif
#ifndef RECOVERY_WATCHDOG_MS
#define RECOVERY_WATCHDOG_MS 2000u
#endif
#define HCLK_MHZ 240u

static volatile uint32_t s_ms, s_kick_ms;
static volatile bool s_watch;           /* the watchdog starts with the first hw_kick() */

static inline void cpsid(void) { __asm volatile("cpsid i" ::: "memory"); }
static inline void cpsie(void) { __asm volatile("cpsie i" ::: "memory"); }
static inline void dsb(void) { __asm volatile("dsb" ::: "memory"); }

_Noreturn void fault_recover(void);
void SysTick_Handler(void);
void DMA1_Channel1_IRQHandler(void);
void UART5_IRQHandler(void);

/* ---- RF power -------------------------------------------------------------------------- */
#define PB4 0x10u                       /* BGT24 transmit enable */
#define PB5 0x20u                       /* RF and baseband power */

void hw_rf_off(void)
{
    GPIO_CLR(GPIOB_BASE) = PB4;
    GPIO_CLR(GPIOB_BASE) = PB5;
}

/* ---- Recovery: "TAGM" at 0x08004800, then SYSRESETREQ ------------------------------------- */
static bool fmc_wait(void)
{
    for (uint32_t i = 0; i < 40000000u; i++) {          /* more than 1 s at each clock */
        if ((FMC_STS & 1u) == 0u) {
            return true;
        }
    }
    return false;
}

/* Keys go only to a locked controller. MG 01 can interrupt the erase of MG 07, so the
 * controller can be busy or unlocked here. */
static void fmc_unlock(void)
{
    (void)fmc_wait();
    if (FMC_CTRL & 0x80u) {
        FMC_UNLOCK = FMC_KEY1;
        FMC_UNLOCK = FMC_KEY2;
    }
    if (FMC_CTRL2 & 0x80u) {
        FMC_UNLOCK2 = FMC_KEY1;
        FMC_UNLOCK2 = FMC_KEY2;
    }
    FMC_CTRL &= ~0x03u;
}

static void fmc_lock(void)
{
    FMC_CTRL |= 0x80u;
    FMC_CTRL2 |= 0x80u;
}

static void tagm_erase(void)
{
    FMC_STS = 0x34u;                    /* clear old error flags: stock does not erase if one is set */
    FMC_CTRL |= 0x02u;                  /* sector erase */
    FMC_ADDR = TAGM_PAGE;
    FMC_CTRL |= 0x40u;                  /* start */
    (void)fmc_wait();
    FMC_CTRL &= ~0x02u;
}

static _Noreturn void system_reset(void)
{
    dsb();
    SCB_AIRCR = (SCB_AIRCR & 0x700u) | AIRCR_SYSRESETREQ;
    dsb();
    for (;;) {
    }
}

/* Runs from the UART interrupt, from main and from a fault. It uses no data in RAM except the
 * stack, and it needs no clock set-up (the flash controller uses HICK). */
bool hw_recovery_enter(void)
{
    cpsid();
    hw_rf_off();
    for (uint32_t i = 0; i < 3u; i++) {
        fmc_unlock();
        tagm_erase();
        FMC_CTRL |= 0x01u;              /* program */
        REG32(TAGM_PAGE) = TAGM_MAGIC;
        (void)fmc_wait();
        FMC_CTRL &= ~0x01u;
        fmc_lock();
        if (REG32(TAGM_PAGE) == TAGM_MAGIC) {
            system_reset();
        }
    }
    cpsie();
    return false;
}

void hw_tagm_clear(void)
{
    fmc_unlock();                       /* interrupts stay on: MG 01 must work here also */
    tagm_erase();
    fmc_lock();
}

_Noreturn void fault_recover(void)
{
    (void)hw_recovery_enter();
    system_reset();                     /* flash does not accept TAGM: restart the application */
}

/* ---- Clocks ------------------------------------------------------------------------------ */
static void wait_bits(volatile uint32_t *reg, uint32_t mask, uint32_t value)
{
    for (uint32_t i = 0; i < 2000000u; i++) {
        if ((*reg & mask) == value) {
            return;
        }
    }
    fault_recover();                    /* stock waits without limit here */
}

void hw_clock_init(void)
{
    SYST_CTRL = 0;                      /* the bootloader can leave interrupts on */
    for (uint32_t i = 0; i < 3u; i++) {
        NVIC_ICER(i) = 0xFFFFFFFFu;
        NVIC_ICPR(i) = 0xFFFFFFFFu;
    }
    SCB_ICSR = 1u << 25;                /* clear a pending SysTick */

    CRM_CTRL |= 1u;                     /* HICK on, then back to the reset clock state */
    wait_bits(&CRM_CTRL, 2u, 2u);
    CRM_CFG &= 0xE8FF000Cu;
    wait_bits(&CRM_CFG, 0xCu, 0u);
    CRM_CTRL &= 0xFEF6FFFFu;
    CRM_CTRL &= 0xFFFBFFFFu;
    CRM_CFG &= 0x1700FFFFu;
    CRM_MISC1 &= 0xFEFEFF00u;
    CRM_CLKINT = 0x009F0000u;

    CRM_CFG |= 0x2000u;                 /* APB2 = HCLK / 2 */
    CRM_CFG |= 0x0400u;                 /* APB1 = HCLK / 2 */
    CRM_CFG |= 0xE02C0000u;             /* PLL = HICK / 2 * 60 = 240 MHz */
    CRM_CTRL |= 0x01000000u;
    wait_bits(&CRM_CTRL, 0x02000000u, 0x02000000u);
    CRM_MISC3 |= 0x30u;                 /* automatic step for a switch above 108 MHz */
    CRM_CFG = (CRM_CFG & ~3u) | 2u;
    wait_bits(&CRM_CFG, 0xCu, 8u);
    CRM_MISC3 &= ~0x30u;

    SYST_LOAD = HCLK_MHZ * 1000u - 1u;
    SCB_SHPR_SYSTICK = 0xF0;
    SYST_VAL = 0;
    SYST_CTRL = 7u;

    CRM_MISC1 |= 0xA0000000u;           /* clock output divider and source, as in stock. PA8 is */
    CRM_CFG |= 0x04000000u;             /* not an alternate-function pin, so no clock comes out */
}

/* ---- Time -------------------------------------------------------------------------------- */
uint32_t hw_ms(void) { return s_ms; }

uint32_t hw_us(void)
{
    uint32_t a, v, load;
    do {
        a = s_ms;
        v = SYST_VAL;
        load = SYST_LOAD;
    } while (a != s_ms);
    return a * 1000u + (load - v) / ((load + 1u) / 1000u);
}

void hw_wfi(void) { __asm volatile("wfi"); }

void hw_kick(void)
{
    s_kick_ms = s_ms;
    s_watch = true;
}

void SysTick_Handler(void)
{
    uint32_t t = s_ms + 1u;
    s_ms = t;
    if (s_watch && t - s_kick_ms > RECOVERY_WATCHDOG_MS) {
        fault_recover();                /* main() stands still */
    }
}

/* ---- UART5 ------------------------------------------------------------------------------- */
#define RING 512u
static uint8_t s_ring[RING];
static volatile uint32_t s_head, s_tail, s_uart_err;
static uint8_t s_mg01;

static void gpio_cfg(uint32_t port, uint32_t pin, uint32_t mode)
{
    uint32_t sh = (pin & 7u) * 4u;
    if (pin < 8u) {
        GPIO_CFGL(port) = (GPIO_CFGL(port) & ~(0xFu << sh)) | mode << sh;
    } else {
        GPIO_CFGH(port) = (GPIO_CFGH(port) & ~(0xFu << sh)) | mode << sh;
    }
}

static void irq_enable(uint32_t irq, uint8_t prio)
{
    NVIC_IPR(irq) = prio;
    NVIC_ISER(irq >> 5) = 1u << (irq & 31u);
}

static void uart_cfg(uint32_t b, uint16_t baudr)
{
    UART_CTRL2(b) = 0;
    UART_CTRL1(b) = 0x000C;             /* transmitter and receiver, 8N1 */
    UART_CTRL3(b) = 0;
    UART_BAUDR(b) = baudr;
}

void hw_uart_init(void)
{
    CRM_APB2EN |= 0x9u;                 /* IOMUX, GPIOB */
    CRM_APB1EN |= 0x00100000u;          /* UART5 */
    hw_rf_off();
    IOMUX_REMAP6 |= 1u;                 /* UART5 on PB9 / PB8, not PC12 / PD2 */
    gpio_cfg(GPIOB_BASE, 9, 0xA);       /* TX: alternate function, push-pull */
    gpio_cfg(GPIOB_BASE, 8, 0x4);       /* RX: floating input */
    uart_cfg(UART5_BASE, 0x0412);       /* 120 MHz / 1042 = 115163 baud */
    UART_CTRL1(UART5_BASE) |= 0x0020;   /* receive interrupt */
    UART_CTRL1(UART5_BASE) |= 0x2000;   /* on */
    irq_enable(IRQ_UART5, 0x00);        /* highest: MG 01 must stop everything else */
}

void UART5_IRQHandler(void)
{
    uint32_t sts = UART_STS(UART5_BASE);
    if ((sts & (UART_STS_RDBF | UART_STS_ERR)) == 0u) {
        return;
    }
    uint8_t b = (uint8_t)UART_DT(UART5_BASE);           /* also clears the error flags */
    if (sts & UART_STS_ERR) {
        s_uart_err++;
    }
    if ((sts & UART_STS_RDBF) == 0u) {
        return;
    }
    if (mg01_match(&s_mg01, b)) {
        (void)hw_recovery_enter();      /* returns only if the flash write failed three times */
    }
    uint32_t next = (s_head + 1u) & (RING - 1u);
    if (next != s_tail) {
        s_ring[s_head] = b;
        s_head = next;
    } else {
        s_uart_err++;
    }
}

bool hw_uart_get(uint8_t *b)
{
    uint32_t t = s_tail;
    if (t == s_head) {
        return false;
    }
    *b = s_ring[t];
    s_tail = (t + 1u) & (RING - 1u);
    return true;
}

uint32_t hw_uart_errors(void) { return s_uart_err; }

void hw_uart_write(const uint8_t *p, uint32_t n)
{
    while (n--) {
        UART_DT(UART5_BASE) = *p++;
        for (uint32_t i = 0; i < 100000u && (UART_STS(UART5_BASE) & UART_STS_TDC) == 0u; i++) {
        }
    }
}

/* ---- Radar peripherals ------------------------------------------------------------------- */
static uint16_t s_ramp[CHIRP_SAMPLES], s_adc[CHIRP_SAMPLES];
static volatile uint32_t s_chirp;
static volatile bool s_done;
static uint32_t s_t0;

void hw_radar_init(void)
{
    vco_ramp(s_ramp);
    CRM_APB2EN |= 0x265Du;              /* IOMUX, GPIOA, B, C, E, ADC1, ADC2, TMR8 */
    CRM_APB1EN |= 0x20080000u;          /* DAC, UART4 */
    CRM_CFG = (CRM_CFG & ~0x1000C000u) | 0x4000u;       /* ADC clock = APB2 / 4 = 30 MHz */
    CRM_AHBEN |= 0x3u;                  /* DMA1, DMA2 */

    hw_rf_off();
    gpio_cfg(GPIOB_BASE, 4, 0x2);       /* outputs, push-pull */
    IOMUX_REMAP = (IOMUX_REMAP & ~0x07000000u) | 0x01000000u;   /* SWD only: PB4 is free */
    gpio_cfg(GPIOC_BASE, 10, 0xA);      /* UART4 pins and PE2 as in stock. The 48-pin package */
    gpio_cfg(GPIOC_BASE, 11, 0xA);      /* does not have these pins */
    gpio_cfg(GPIOE_BASE, 2, 0x2);
    gpio_cfg(GPIOA_BASE, 1, 0x0);       /* ADC1 input 1: baseband signal */
    gpio_cfg(GPIOA_BASE, 2, 0x0);
    gpio_cfg(GPIOB_BASE, 5, 0x1);
    hw_rf_off();
    uart_cfg(UART4_BASE, 0x30D4);       /* 9600 baud. No interrupt: this firmware does not use it */
    UART_CTRL1(UART4_BASE) |= 0x2000;

    DAC_CTRL = (DAC_CTRL & ~0x0FFEu) | 0x000Cu;         /* DAC1 (PA4): trigger TMR8 */
    DAC_CTRL |= 0x1000u;                                /* with DMA */
    DAC_CTRL |= 0x0001u;
    DAC_CTRL = (DAC_CTRL & ~0x0FFE0000u) | 0x003C0000u; /* DAC2 (PA5): software trigger */
    DAC_CTRL |= 0x00010000u;

    ADC_CTRL1(ADC1_BASE) = (ADC_CTRL1(ADC1_BASE) & ~0xF0100u) | 0x100u;
    ADC_CTRL2(ADC1_BASE) = (ADC_CTRL2(ADC1_BASE) & 0xFFF1F7FDu) | 0x000C0000u;  /* trigger 6 */
    ADC_OSQ1(ADC1_BASE) &= ~0x00F00000u;
    ADC_SPT2(ADC1_BASE) &= ~(7u << 3);
    ADC_OSQ3(ADC1_BASE) = (ADC_OSQ3(ADC1_BASE) & ~0x1Fu) | 1u;
    ADC_CTRL2(ADC1_BASE) |= 0x00100000u;
    IOMUX_REMAP8 |= 0x20u;                              /* trigger 6 = TMR8 TRGO */
    ADC_CTRL2(ADC1_BASE) |= 0x100u;                     /* DMA */
    ADC_CTRL2(ADC1_BASE) |= 0x001u;

    gpio_cfg(GPIOB_BASE, 1, 0x0);                       /* ADC2 input 9: temperature signal */
    ADC_CTRL1(ADC2_BASE) &= ~0xF0100u;
    ADC_CTRL2(ADC2_BASE) = (ADC_CTRL2(ADC2_BASE) & 0xFFF1F7FDu) | 0x000E0000u;  /* software */
    ADC_OSQ1(ADC2_BASE) &= ~0x00F00000u;
    ADC_SPT2(ADC2_BASE) = (ADC_SPT2(ADC2_BASE) & ~(7u << 27)) | 1u << 27;
    ADC_OSQ3(ADC2_BASE) = (ADC_OSQ3(ADC2_BASE) & ~0x1Fu) | 9u;
    ADC_CTRL2(ADC2_BASE) |= 0x00100000u;
    ADC_CTRL2(ADC2_BASE) |= 0x001u;

    TMR8_CTRL1 &= (uint16_t)~0x0370u;
    TMR8_PR = 14u;                      /* 240 MHz / 8 / 15 = 2.0 MHz sample clock */
    TMR8_DIV = 7u;
    TMR8_RPR = 0;
    TMR8_SWEVT = 1u;
    TMR8_CTRL1 |= 0x80u;
    TMR8_CTRL2 = (TMR8_CTRL2 & ~0x70u) | 0x20u;         /* TRGO = overflow */
    irq_enable(IRQ_DMA1_CH1, 0x40);
}

static void dma_set(uint32_t ch, uint32_t ctrl, uint32_t n, uint32_t paddr, const volatile void *maddr)
{
    DMA_CTRL(ch) &= 0xFFFEu;
    DMA_CTRL(ch) = 0;
    DMA_DTCNT(ch) = n;
    DMA_PADDR(ch) = paddr;
    DMA_MADDR(ch) = (uint32_t)(uintptr_t)maddr;
    DMA_CTRL(ch) = ctrl;
    DMA_CTRL(ch) |= 2u;
    DMA_CTRL(ch) |= 1u;
}

static void ramp_arm(uint32_t n)
{
    DMA2_CLR = 0xF00u;
    dma_set(DMA2_C3, 0x25B0u, n, DAC_D1DTH12R_ADDR, s_ramp);
}

static void bias_set(uint16_t dac2)
{
    DAC_D2DTH12R = dac2;
    DAC_SWTRG |= 2u;
}

static void chirp_arm(void)
{
    ramp_arm(CHIRP_SAMPLES);
    DMA1_CLR = 0xFu;
    dma_set(DMA1_C1, 0x25A0u, CHIRP_SAMPLES, ADC1_BASE + 0x4Cu, s_adc);
}

/* The Doppler scale needs an exact chirp period. Stock gets 99.59 us from the run time of its
 * interrupt code. Here SysTick sets it. The loop limit stops the wait if SysTick fails. */
static void chirp_start(bool wait)
{
    for (uint32_t i = 0; wait && i < 6000u; i++) {
        uint32_t v = SYST_VAL;
        uint32_t cyc = s_t0 >= v ? s_t0 - v : s_t0 + HCLK_MHZ * 1000u - v;
        if (cyc >= CHIRP_PERIOD_CYC) {
            break;
        }
    }
    s_t0 = SYST_VAL;
    TMR8_CTRL1 |= 1u;
}

void DMA1_Channel1_IRQHandler(void)
{
    if ((DMA1_STS & 2u) == 0u) {
        return;
    }
    TMR8_CTRL1 &= (uint16_t)~1u;
    DMA1_CLR = 2u;
    uint32_t c = s_chirp;
    if (s_done || c >= CHIRPS) {
        return;
    }
    uint16_t *d = dsp_chirp_slot(c);
    for (uint32_t i = 0; i < FFT_N; i++) {
        d[i] = s_adc[CHIRP_SKIP + i];
    }
    s_chirp = ++c;
    if (c < CHIRPS) {
        chirp_arm();
        chirp_start(true);
    } else {
        s_done = true;
    }
}

void hw_rf_warmup(uint16_t dac2)
{
    GPIO_CLR(GPIOB_BASE) = PB4;
    bias_set(dac2);
    ramp_arm(1);
    GPIO_SCR(GPIOB_BASE) = PB5;
}

uint16_t hw_temp_adc(void)
{
    ADC_CTRL2(ADC2_BASE) |= 0x00500000u;
    for (uint32_t i = 0; i < 65535u; i++) {
        if (ADC_STS(ADC2_BASE) & 2u) {
            ADC_STS(ADC2_BASE) = ~2u;
            return (uint16_t)ADC_ODT(ADC2_BASE);
        }
    }
    return 0xFFFFu;
}

bool hw_capture(uint16_t dac2)
{
    s_chirp = 0;
    s_done = false;
    GPIO_SCR(GPIOB_BASE) = PB4;
    bias_set(dac2);
    chirp_arm();
    uint32_t start = s_ms;
    chirp_start(false);
    while (!s_done && s_ms - start < 30u) {             /* polls as in stock: no sleep noise */
    }
    bool ok = s_done;
    s_done = true;                      /* a late interrupt must not start a chirp */
    TMR8_CTRL1 &= (uint16_t)~1u;
    hw_rf_off();
    return ok;
}

/* ---- Idle clock (experimental, off in the default build) ----------------------------------- */
void hw_idle_clock(bool slow)
{
#if IDLE_AHB_DIV2
    static bool s_slow;
    if (slow == s_slow) {
        return;
    }
    for (uint32_t i = 0; i < 100000u && (UART_STS(UART5_BASE) & UART_STS_TDC) == 0u; i++) {
    }
    cpsid();
    if (slow) {                         /* AHB / 2 and APB1 / 1: PCLK1 stays 120 MHz for UART5 */
        CRM_CFG = (CRM_CFG & ~0x7F0u) | 0x080u;
        SYST_LOAD = HCLK_MHZ * 500u - 1u;
    } else {
        CRM_MISC3 |= 0x30u;
        CRM_CFG = (CRM_CFG & ~0x7F0u) | 0x400u;
        for (uint32_t i = 0; i < 20u; i++) {
            __asm volatile("nop");
        }
        CRM_MISC3 &= ~0x30u;
        SYST_LOAD = HCLK_MHZ * 1000u - 1u;
    }
    SYST_VAL = 0;
    s_slow = slow;
    dsb();
    cpsie();
#else
    (void)slow;
#endif
}
