#ifndef L508_HW_H
#define L508_HW_H

#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))
#define REG16(addr) (*(volatile uint16_t *)(addr))
#define REG8(addr)  (*(volatile uint8_t *)(addr))

/* GPIO / POWER / SCB ------------------------------------------------ */
#define GPIO_BASE       0x50000000UL
#define GPIO_OUT        REG32(GPIO_BASE + 0x504)
#define GPIO_OUTSET     REG32(GPIO_BASE + 0x508)
#define GPIO_OUTCLR     REG32(GPIO_BASE + 0x50C)
#define GPIO_IN         REG32(GPIO_BASE + 0x510)
#define GPIO_PIN_CNF(n) REG32(GPIO_BASE + 0x700 + 4UL * (n))

#define POWER_GPREGRET  REG32(0x4000051CUL)

#define SCB_VTOR        REG32(0xE000ED08UL)
#define SCB_AIRCR       REG32(0xE000ED0CUL)

/* UARTE0 (radar link) ----------------------------------------------- */
#define UARTE0_BASE     0x40002000UL
#define UARTE_TASKS_STARTRX REG32(UARTE0_BASE + 0x000)
#define UARTE_TASKS_STOPRX  REG32(UARTE0_BASE + 0x004)
#define UARTE_TASKS_STARTTX REG32(UARTE0_BASE + 0x008)
#define UARTE_TASKS_STOPTX  REG32(UARTE0_BASE + 0x00C)
#define UARTE_EVENTS_RXDRDY REG32(UARTE0_BASE + 0x108)
#define UARTE_EVENTS_ENDRX  REG32(UARTE0_BASE + 0x110)
#define UARTE_EVENTS_ENDTX  REG32(UARTE0_BASE + 0x120)
#define UARTE_EVENTS_ERROR  REG32(UARTE0_BASE + 0x124)
#define UARTE_ENABLE        REG32(UARTE0_BASE + 0x500)
#define UARTE_PSELTXD       REG32(UARTE0_BASE + 0x50C)
#define UARTE_PSELRXD       REG32(UARTE0_BASE + 0x514)
#define UARTE_BAUDRATE      REG32(UARTE0_BASE + 0x524)
#define UARTE_RXD_PTR       REG32(UARTE0_BASE + 0x534)
#define UARTE_RXD_MAXCNT    REG32(UARTE0_BASE + 0x538)
#define UARTE_RXD_AMOUNT    REG32(UARTE0_BASE + 0x53C)
#define UARTE_TXD_PTR       REG32(UARTE0_BASE + 0x544)
#define UARTE_TXD_MAXCNT    REG32(UARTE0_BASE + 0x548)
#define UARTE_CONFIG        REG32(UARTE0_BASE + 0x56C)

/* SAADC -------------------------------------------------------------- */
#define SAADC_BASE          0x40007000UL
#define SAADC_TASKS_START   REG32(SAADC_BASE + 0x000)
#define SAADC_TASKS_SAMPLE  REG32(SAADC_BASE + 0x004)
#define SAADC_TASKS_STOP    REG32(SAADC_BASE + 0x008)
#define SAADC_EVENTS_END    REG32(SAADC_BASE + 0x104)
#define SAADC_ENABLE        REG32(SAADC_BASE + 0x500)
#define SAADC_CH0_PSELP     REG32(SAADC_BASE + 0x510)
#define SAADC_CH0_PSELN     REG32(SAADC_BASE + 0x514)
#define SAADC_CH0_CONFIG    REG32(SAADC_BASE + 0x518)
#define SAADC_RESOLUTION    REG32(SAADC_BASE + 0x5F0)
#define SAADC_OVERSAMPLE    REG32(SAADC_BASE + 0x5F4)
#define SAADC_RESULT_PTR    REG32(SAADC_BASE + 0x400)
#define SAADC_RESULT_MAXCNT REG32(SAADC_BASE + 0x404)
#define SAADC_RESULT_AMOUNT REG32(SAADC_BASE + 0x40C)

/* PWM0 (4 LED channels) ---------------------------------------------- */
#define PWM0_BASE           0x4001C000UL
#define PWM_TASKS_STOP      REG32(PWM0_BASE + 0x004)
#define PWM_TASKS_SEQSTART0 REG32(PWM0_BASE + 0x008)
#define PWM_ENABLE          REG32(PWM0_BASE + 0x500)
#define PWM_MODE            REG32(PWM0_BASE + 0x504)
#define PWM_COUNTERTOP      REG32(PWM0_BASE + 0x508)
#define PWM_PRESCALER       REG32(PWM0_BASE + 0x50C)
#define PWM_DECODER         REG32(PWM0_BASE + 0x510)
#define PWM_LOOP            REG32(PWM0_BASE + 0x514)
#define PWM_SEQ0_PTR        REG32(PWM0_BASE + 0x520)
#define PWM_SEQ0_CNT        REG32(PWM0_BASE + 0x524)
#define PWM_SEQ0_REFRESH    REG32(PWM0_BASE + 0x528)
#define PWM_SEQ0_ENDDELAY   REG32(PWM0_BASE + 0x52C)
#define PWM_PSEL_OUT0       REG32(PWM0_BASE + 0x560)
#define PWM_PSEL_OUT1       REG32(PWM0_BASE + 0x564)
#define PWM_PSEL_OUT2       REG32(PWM0_BASE + 0x568)
#define PWM_PSEL_OUT3       REG32(PWM0_BASE + 0x56C)

/* Pin assignments recovered from stock 0.116 -------------------------- */
#define PIN_UART_TX        2
#define PIN_UART_RX        3
#define PIN_RADAR_CTRL     11
#define PIN_LED0           16
#define PIN_LED1           17
#define PIN_LED2           18
#define PIN_LED3           19
#define PIN_BUTTON         20
#define PIN_CHG_SENSE_A    5
#define PIN_CHG_SENSE_B    29
#define PIN_CHG_CTRL_A     22
#define PIN_CHG_CTRL_B     31
#define PIN_I2C_SCL        8
#define PIN_I2C_SDA        7
#define PIN_BATT_AIN       5   /* SAADC PSELP: 5 = AIN4 = P0.28 */
#define PIN_NTC_AIN        7   /* SAADC PSELP: 7 = AIN6 = P0.30 */

#endif /* L508_HW_H */
