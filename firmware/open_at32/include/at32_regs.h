/* AT32F403A registers that this firmware uses. Names follow the Artery manual.
 * Each address was seen in a register trace of stock image 0.112. */
#ifndef AT32_REGS_H
#define AT32_REGS_H
#include <stdint.h>

#define REG32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define REG16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define REG8(a)  (*(volatile uint8_t *)(uintptr_t)(a))

/* Core */
#define SYST_CTRL   REG32(0xE000E010u)
#define SYST_LOAD   REG32(0xE000E014u)
#define SYST_VAL    REG32(0xE000E018u)
#define NVIC_ISER(n) REG32(0xE000E100u + 4u * (n))
#define NVIC_ICER(n) REG32(0xE000E180u + 4u * (n))
#define NVIC_ICPR(n) REG32(0xE000E280u + 4u * (n))
#define NVIC_IPR(irq) REG8(0xE000E400u + (irq))
#define SCB_ICSR    REG32(0xE000ED04u)
#define SCB_VTOR    REG32(0xE000ED08u)
#define SCB_AIRCR   REG32(0xE000ED0Cu)
#define SCB_SHPR_SYSTICK REG8(0xE000ED23u)
#define AIRCR_SYSRESETREQ 0x05FA0004u

#define IRQ_DMA1_CH1 11u
#define IRQ_UART5    53u

/* CRM (clock and reset) */
#define CRM_CTRL    REG32(0x40021000u)
#define CRM_CFG     REG32(0x40021004u)
#define CRM_CLKINT  REG32(0x40021008u)
#define CRM_AHBEN   REG32(0x40021014u)
#define CRM_APB2EN  REG32(0x40021018u)
#define CRM_APB1EN  REG32(0x4002101Cu)
#define CRM_MISC1   REG32(0x40021030u)
#define CRM_MISC3   REG32(0x40021054u)

/* FMC (flash) */
#define FMC_UNLOCK  REG32(0x40022004u)
#define FMC_STS     REG32(0x4002200Cu)
#define FMC_CTRL    REG32(0x40022010u)
#define FMC_ADDR    REG32(0x40022014u)
#define FMC_UNLOCK2 REG32(0x40022044u)
#define FMC_CTRL2   REG32(0x40022050u)
#define FMC_KEY1 0x45670123u
#define FMC_KEY2 0xCDEF89ABu

/* IOMUX and GPIO */
#define IOMUX_REMAP  REG32(0x40010004u)
#define IOMUX_REMAP6 REG32(0x40010028u)
#define IOMUX_REMAP8 REG32(0x40010030u)
#define GPIOA_BASE 0x40010800u
#define GPIOB_BASE 0x40010C00u
#define GPIOC_BASE 0x40011000u
#define GPIOE_BASE 0x40011800u
#define GPIO_CFGL(p) REG32((p) + 0x00u)
#define GPIO_CFGH(p) REG32((p) + 0x04u)
#define GPIO_SCR(p)  REG32((p) + 0x10u)
#define GPIO_CLR(p)  REG32((p) + 0x14u)

/* USART */
#define UART4_BASE 0x40004C00u
#define UART5_BASE 0x40005000u
#define UART_STS(b)   REG16((b) + 0x00u)
#define UART_DT(b)    REG16((b) + 0x04u)
#define UART_BAUDR(b) REG16((b) + 0x08u)
#define UART_CTRL1(b) REG16((b) + 0x0Cu)
#define UART_CTRL2(b) REG16((b) + 0x10u)
#define UART_CTRL3(b) REG16((b) + 0x14u)
#define UART_STS_ERR   0x0Fu
#define UART_STS_RDBF  0x20u
#define UART_STS_TDC   0x40u

/* DAC */
#define DAC_CTRL    REG32(0x40007400u)
#define DAC_SWTRG   REG32(0x40007404u)
#define DAC_D1DTH12R_ADDR 0x40007408u
#define DAC_D2DTH12R REG32(0x40007414u)

/* ADC */
#define ADC1_BASE 0x40012400u
#define ADC2_BASE 0x40012800u
#define ADC_STS(b)   REG32((b) + 0x00u)
#define ADC_CTRL1(b) REG32((b) + 0x04u)
#define ADC_CTRL2(b) REG32((b) + 0x08u)
#define ADC_SPT1(b)  REG32((b) + 0x0Cu)
#define ADC_SPT2(b)  REG32((b) + 0x10u)
#define ADC_OSQ1(b)  REG32((b) + 0x2Cu)
#define ADC_OSQ3(b)  REG32((b) + 0x34u)
#define ADC_ODT(b)   REG32((b) + 0x4Cu)

/* TMR8 */
#define TMR8_CTRL1 REG16(0x40013400u)
#define TMR8_CTRL2 REG16(0x40013404u)
#define TMR8_SWEVT REG16(0x40013414u)
#define TMR8_DIV   REG16(0x40013428u)
#define TMR8_PR    REG32(0x4001342Cu)
#define TMR8_RPR   REG16(0x40013430u)

/* DMA */
#define DMA1_STS  REG32(0x40020000u)
#define DMA1_CLR  REG32(0x40020004u)
#define DMA2_STS  REG32(0x40020400u)
#define DMA2_CLR  REG32(0x40020404u)
#define DMA1_C1   0x40020008u
#define DMA2_C3   0x40020430u
#define DMA_CTRL(c)  REG32((c) + 0x0u)
#define DMA_DTCNT(c) REG32((c) + 0x4u)
#define DMA_PADDR(c) REG32((c) + 0x8u)
#define DMA_MADDR(c) REG32((c) + 0xCu)

/* Fixed image and boot addresses */
#define APP_BASE   0x08005000u
#define TAGM_PAGE  0x08004800u
#define TAGM_MAGIC 0x4D474154u

#endif
