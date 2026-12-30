@ Opt-in idle clock-scaling patch for the Magene L508 AT32F403A radar image (stock 0.112):
@   --idle-clock-scale (requires --live-tune)
@
@ Placed at 0x08006420 inside the proven dead-code cave 0x080060a8..0x08006753
@ (arm_cfft_radix8by4_f32), after live_tune.s (0x080060a8..0x08006413).
@ hook_sleep (0x0800dea0) branches to live_sleep_ahb2 instead of live_sleep (0x08006278).
@
@ During the inter-frame WFI sleep window (while PB4 = PB5 = 0), switches CRM_CFG in one
@ write from AHB/1 + APB1/2 (HCLK = 240 MHz, PCLK1 = 120 MHz) to AHB/2 + APB1/1
@ (HCLK = 120 MHz, PCLK1 = 120 MHz), keeping UART5 at 115200 baud with no BAUDR change,
@ and updates SysTick LOAD to 119999 so the 1 ms tick stays 1 ms.
@ On exit (sleep complete or UART5 RX byte arrived), enables CRM_MISC3 auto-step (0x30),
@ restores the saved CRM_CFG (240 MHz / 120 MHz), waits >= 20 NOPs, disables auto-step,
@ and restores SysTick LOAD = 239999.
@
@ Runtime safety guards (any failure falls back to stock-clock 240 MHz WFI or returns):
@   1. sleep_ms == 0                       -> return immediately
@   2. UART5 RX ring count ([0x20000832]) != 0 -> return immediately (do not scale clocks)
@   3. GPIOB_ODT ([0x40010c0c]) & 0x30 != 0    -> fallback 240 MHz WFI (PB4 or PB5 high)
@   4. UART5_STS ([0x40005000]) & 0x40 == 0    -> bounded poll (100k reads); timeout -> fallback
@   5. Re-check UART5 RX ring count after CPSID i -> unmask and return if byte arrived
@   6. (CRM_CFG & 0x7fc) != 0x408          -> unmask and fallback 240 MHz WFI
@
@ Assemble: llvm-mc --triple=thumbv7em-none-eabihf --mcpu=cortex-m4 --filetype=obj
        .syntax unified
        .thumb
        .set    ORG, 0x08006000
        .text

        .set    STATE, 0x20027000
        .set    S_SLEEP, 5
        .set    S_IDLE, 6
        .set    S_HOLD, 7
        .set    S_COUNT, 38

        .set    CRM_CFG_OFF, 0x04
        .set    CRM_MISC3_OFF, 0x54
        .set    SYST_LOAD_OFF, 0x04
        .set    SYST_VAL_OFF, 0x08
        .set    GPIOB_ODT_OFF, 0x0c

@ ==== CAVE EXTENSION (0x08006420 .. < 0x08006754) ====================================
        .org    0x08006420 - ORG, 0
live_sleep_ahb2:
        @ Adaptive-idle policy (identical to live_sleep in live_tune.s)
        ldr     r3, state
        ldr     r2, ram
        ldrb    r0, [r3, #S_SLEEP]
        ldrb    r1, [r3, #S_HOLD]
        cbz     r1, 1f                  @ no adaptive idle in this image
        ldrb.w  r6, [r3, #S_COUNT]
        ldr     r4, report
        ldr     r4, [r4, #4]            @ targets in this report
        ldr     r5, [r2, #0x30]         @ live tracks, confirmed or not
        orrs    r4, r5
        it      ne
        movne   r6, #0
        cmp     r6, r1
        ite     hs
        ldrbhs  r0, [r3, #S_IDLE]
        addlo   r6, #1
        strb.w  r6, [r3, #S_COUNT]
1:      ldr     r1, scr
        ldr     r3, [r1]
        bic     r3, r3, #4              @ SLEEPDEEP = 0
        str     r3, [r1]

        @ Guard 1 & 2: zero sleep or UART5 RX byte already pending
        cmp     r0, #0
        beq     done
        ldrh.w  r1, [r2, #0x832]        @ UART5 RX ring count
        cmp     r1, #0
        bne     done

        @ Guard 3: require PB4 = PB5 = 0 before touching CRM
        ldr     r4, gpiob
        ldr     r1, [r4, #GPIOB_ODT_OFF]
        tst     r1, #0x30
        bne     fallback_wfi

        @ Guard 4: wait for UART5_STS bit 6 (TDC = transmit complete), bounded
        ldr     r4, uart5
        movw    r5, #0x86a0             @ 100,000 iterations
        movt    r5, #0x1
2:      ldr     r1, [r4]
        tst     r1, #0x40
        bne     3f
        subs    r5, #1
        bne     2b
        b       fallback_wfi

3:      ldr     r4, crm
        ldr     r5, systick
        cpsid   i

        @ Guard 5: re-check UART5 RX ring count inside critical section
        ldrh.w  r1, [r2, #0x832]
        cbnz    r1, abort_done

        @ Guard 6: require SCLKSTS = PLL (0x8), AHBDIV = /1 (0x00), APB1DIV = /2 (0x400)
        ldr     r6, [r4, #CRM_CFG_OFF]  @ save original CRM_CFG
        movw    r1, #0x07fc
        and     r3, r6, r1
        cmp     r3, #0x0408
        bne     abort_wfi

        @ Enter AHB/2 + APB1/1 in one write (HCLK = 120 MHz, PCLK1 = 120 MHz)
        bic     r3, r6, #0x07f0
        orr     r3, r3, #0x0080
        str     r3, [r4, #CRM_CFG_OFF]

        @ Keep SysTick at 1 ms (120,000 cycles - 1)
        ldr     r3, load_120m
        movs    r1, #0
        str     r3, [r5, #SYST_LOAD_OFF]
        str     r1, [r5, #SYST_VAL_OFF]
        dsb
        isb
        cpsie   i

        @ 1 ms WFI loop with immediate exit on any UART5 RX byte
4:      ldrh.w  r1, [r2, #0x832]
        cbnz    r1, 5f
        wfi
        subs    r0, #1
        bne     4b

        @ Exit: restore saved CRM_CFG (240 MHz / 120 MHz) with auto-step enabled
5:      cpsid   i
        ldr     r3, [r4, #CRM_MISC3_OFF]
        orr     r3, r3, #0x30           @ AUTO_STEP_EN = 0b11 (>108 MHz switch)
        str     r3, [r4, #CRM_MISC3_OFF]
        dsb
        str     r6, [r4, #CRM_CFG_OFF]  @ restore saved CRM_CFG in one write
        dsb
        movs    r1, #20                 @ >= 20 NOPs while auto-step settles
6:      nop
        subs    r1, #1
        bne     6b
        bic     r3, r3, #0x30           @ AUTO_STEP_EN = 0b00
        str     r3, [r4, #CRM_MISC3_OFF]

        @ Restore SysTick to 1 ms at 240 MHz (240,000 cycles - 1)
        ldr     r3, load_240m
        movs    r1, #0
        str     r3, [r5, #SYST_LOAD_OFF]
        str     r1, [r5, #SYST_VAL_OFF]
        dsb
        isb
        cpsie   i
        b       done

abort_done:
        cpsie   i
        b       done

abort_wfi:
        cpsie   i
fallback_wfi:
        ldrh.w  r1, [r2, #0x832]
        cbnz    r1, done
        wfi
        subs    r0, #1
        bne     fallback_wfi

done:
        b.w     report_epilogue

        .p2align 2
state:      .word   STATE
ram:        .word   0x20000000
report:     .word   0x200004ec
scr:        .word   0xe000ed10
gpiob:      .word   0x40010c00
uart5:      .word   0x40005000
crm:        .word   0x40021000
systick:    .word   0xe000e010
load_120m:  .word   119999
load_240m:  .word   239999
idle_clk_end:

@ ==== HOOKS AND TARGET LABELS ========================================================
        .org    0x0800dea0 - ORG, 0
hook_sleep_ahb2:
        b.w     live_sleep_ahb2
        .org    0x0800deb0 - ORG, 0
report_epilogue:
        nop
