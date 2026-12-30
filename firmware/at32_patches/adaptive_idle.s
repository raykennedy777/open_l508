@ Opt-in patches for the Magene L508 AT32F403A radar image, stock 0.112 only.
@
@ tools/tune_at32.py holds the assembled bytes. tools/test_at32_tuning.py assembles
@ this file again and compares it with those bytes. Each region replaces stock code
@ at a fixed address. No region grows, and no code cave is used.
@
@ The one section starts at ORG, so each `.org` puts a label at its true address and
@ the assembler resolves every branch. The gaps are zero and are never copied.
@
@ Assemble: llvm-mc --triple=thumbv7em-none-eabihf --mcpu=cortex-m4 --filetype=obj
        .syntax unified
        .thumb
        .set    ORG, 0x08007500
        .text

@ ---- Stock functions and labels that the patch uses, in address order
        .org    0x080075f6 - ORG, 0
memcpy:
        .org    0x08007728 - ORG, 0
memclr:

@ ---- Region C (--warmup-wfi): WFI while the two RF warm-up timers run
@ C1, C2: `cbz r0` of states 2 and 3 go to c4 instead of the common exit.
@ C3    : `cbnz r0` skips the second, identical load of the same byte.
@ C4    : the four bytes of that load hold `wfi; b common_exit`.
        .org    0x08007c70 - ORG, 0
c1:     cbz     r0, c4
        .org    0x08007ca2 - ORG, 0
c2:     cbz     r0, c4
        .org    0x08007cd2 - ORG, 0
c3:     cbnz    r0, c_compare
        .org    0x08007cda - ORG, 0
c4:     wfi
        b.n     common_exit
c_compare:                              @ stock `cmp r0, #1`
        .org    0x08007f64 - ORG, 0
common_exit:

@ ---- Region B: 0x0800960c..0x08009627 (28 bytes), sleep(r0 = ms, r3 = 0x20000000)
@ The only caller is region A. A byte in the UART5 RX ring ends the sleep early.
        .org    0x0800960c - ORG, 0
sleep_ms:
        ldr     r1, scr_address
        ldr     r2, [r1]
        bic     r2, r2, #4              @ SLEEPDEEP = 0
        str     r2, [r1]
1:      wfi                             @ SysTick ends each WFI after 1 ms or less
        ldrh.w  r1, [r3, #0x832]        @ UART5 RX ring count
        cbnz    r1, 2f
        subs    r0, #1
        bne     1b
2:      bx      lr
        .org    0x08009628 - ORG, 0
scr_address:                            @ stock literal 0xe000ed10

@ ---- Region A: 0x0800de44..0x0800deaf (108 bytes), tail of the frame-report function
@ In: r8 = '\r', r9 = '\n'. Out: the stock epilogue at 0x0800deb0.
        .org    0x0800de44 - ORG, 0
report_tail:
        ldr     r4, report_address      @ {seq, count, targets[]}
        mov.w   r1, #0x100
        mov     r0, sp
        bl      memclr
        movw    r0, #0x5441             @ "AT"
        movt    r0, #0x58aa             @ type 0xAA, length 0x58
        str     r0, [sp]
        movs    r2, #0x50
        mov     r1, r4
        add.w   r0, sp, #5
        bl      memcpy
        movs    r1, #0x55
        mov     r0, sp
        bl      checksum
        strb.w  r0, [sp, #0x55]
        strb.w  r8, [sp, #0x56]
        strb.w  r9, [sp, #0x57]
        movs    r1, #0x58
        mov     r0, sp
        bl      uart_tx
@ Policy: a target in the report, or any live track, clears the idle counter.
        ldr     r3, ram_address         @ 0x20000000
        ldr     r0, [r4, #4]            @ targets in this report
        ldr     r1, [r3, #0x30]         @ live tracks, confirmed or not
        ldrb    r2, [r3, #3]            @ empty reports so far (stock padding byte)
        orrs    r0, r1
        it      ne
        movne   r2, #0
        movs    r0, #30                 @ ACTIVE_MS
        cmp     r2, #40                 @ HOLD_FRAMES
        ite     hs
        movhs   r0, #150                @ IDLE_MS
        addlo   r2, #1
        strb    r2, [r3, #3]
        bl      sleep_ms
        b.n     epilogue
        .org    0x0800deb0 - ORG, 0
epilogue:
        .org    0x0800deb8 - ORG, 0
report_address:                         @ stock literal 0x200004ec
        .org    0x0800debc - ORG, 0
ram_address:                            @ stock literal 0x20000000
        .org    0x0800df94 - ORG, 0
uart_tx:
        .org    0x0800e000 - ORG, 0
checksum:
        nop
