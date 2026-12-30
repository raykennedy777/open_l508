@ Opt-in patches for the Magene L508 AT32F403A radar image, stock 0.112 only:
@   --live-tune            RAM-only parameters through W 0x23 (MG 0xAE) and W 0x21 (MG 0xAC)
@   --fix-sticky-suppress  releases a suppressed track when its SNR clears the filter
@
@ All new code is in the CAVE, 0x080060a8..0x08006753 (1708 bytes). Stock keeps the CMSIS
@ function arm_cfft_radix8by4_f32 there. Only FFT lengths 32, 256 and 2048 call it, and this
@ firmware uses 64 and 128 only. HOOK_FFT removes the one call, so stock code cannot enter
@ the cave. docs/at32-radar/AT32_LIVE_TUNE_AND_PATCHES.md has the proof.
@
@ tools/tune_at32.py holds the assembled bytes, and writes DEFAULTS and ttc_params.
@ tools/test_at32_tuning.py assembles this file again and compares it with those bytes.
@ Each `.org` puts a label at its true address. The gaps are zero and are never copied.
@
@ Assemble: llvm-mc --triple=thumbv7em-none-eabihf --mcpu=cortex-m4 --filetype=obj
        .syntax unified
        .thumb
        .set    ORG, 0x08006000
        .text

@ ---- RAM. Stock uses nothing above its initial SP, 0x20026fd8. Reset_Handler refuses to
@ start unless the option byte selects 224 KB, so SRAM ends at 0x20038000.
        .set    STATE, 0x20027000
        .set    S_STATUS, 4             @ result of the last command
        .set    S_SLEEP, 5
        .set    S_IDLE, 6
        .set    S_HOLD, 7
        .set    S_MAG, 8                @ then cfar, ttc_range, snr1, snr2, snr3
        .set    S_CFAR, 12
        .set    S_TTC, 16
        .set    S_SNR1, 20
        .set    S_SNR2, 24
        .set    S_SNR3, 28
        .set    S_CRC, 32
        .set    S_VERSION, 34
        .set    S_FLAGS, 35             @ bit 0: adaptive idle, bit 1: sticky fix
        .set    S_ACCEPTED, 36
        .set    S_REJECTED, 37
        .set    S_COUNT, 38             @ empty reports so far, for adaptive idle
        .set    S_DEFAULTS, 40          @ copy of DEFAULTS
        .set    REPLY_LEN, 72           @ STATE bytes that AT 0xAC returns
        .set    S_NEW, 72               @ 36-byte aligned copy of a received block
        .set    S_TX, 112               @ 256 bytes
        .set    S_TABLE, 368            @ 151 floats: the flashed magnitude table
        .set    STATE_LEN, 972

        .set    TABLE, 0x20000204
        .set    TABLE_N, 151
        .set    CLEAR_HITS, 2           @ hits in a row with a clear SNR before a release

@ ==== CAVE ===========================================================================
        .org    0x080060a8 - ORG, 0
defaults:                               @ same layout as TUN1 bytes 0..31; the tool writes it
        .ascii  "TUN1"
        .byte   0                       @ flags
        .byte   30, 0, 0                @ sleep_ms, idle_sleep_ms, hold_frames
        .float  0.0, 16.0, 52.0, 22.5, 25.0, 26.5
ttc_params:
        .word   0x080060a8              @ defaults, or STATE when --live-tune is on

@ ---- Boot: called once from main, then continues in the stock function that it replaced
live_init:
        push    {r4, lr}
        ldr     r4, state
        movw    r1, #STATE_LEN
        mov     r0, r4
        bl      memclr
        movs    r2, #32
        adr     r1, defaults
        add.w   r0, r4, #S_DEFAULTS
        bl      memcpy
        movw    r2, #4 * TABLE_N
        ldr     r1, table
        add.w   r0, r4, #S_TABLE
        bl      memcpy
        movs    r0, #1
        strb.w  r0, [r4, #S_VERSION]
        ldrb.w  r0, defaults + 4
        strb.w  r0, [r4, #S_FLAGS]
        movs    r2, #32
        adr     r1, defaults
        mov     r0, r4
        bl      memcpy
        movs    r0, #0
        strb    r0, [r4, #S_STATUS]
        pop.w   {r4, lr}
        b.w     radar_init

@ ---- MG 0xAE. In: r4 = received frame, r7 = 8. Always continues in the stock short AT 0xAE.
@ nRF 0.116 copies the BLE frame from its first byte, so TUN1 is at payload offset 2.
live_command:
        push    {r4, r5, r6, r7}
        ldrb    r0, [r4, #3]
        cmp     r0, #0xf7
        bne     ack
        ldr     r1, magic
        ldr     r0, [r4, #4]!
        cmp     r0, r1
        beq     1f
        ldr     r0, [r4, #2]!
        cmp     r0, r1
        bne     ack
1:      ldr     r6, state
        add.w   r5, r6, #S_NEW          @ aligned copy: vldr faults on an unaligned address
        movs    r2, #36
        mov     r1, r4
        mov     r0, r5
        bl      memcpy
        mov     r0, r5
        bl      crc16
        movs    r7, #0x81               @ status: bad CRC
        ldrh    r1, [r5, #S_CRC]
        cmp     r0, r1
        bne     reject
        movs    r7, #0x83               @ status: unknown operation
        ldrb    r0, [r5, #4]
        cmp     r0, #0                  @ 0 = no change
        beq     ack
        cmp     r0, #2
        bhi     reject
        beq     restore
@ Operation 1: each value must be in range
        movs    r7, #0x82               @ status: a value is out of range
        ldrb    r0, [r5, #S_SLEEP]
        ldrb    r1, [r5, #S_IDLE]
        ldrb    r2, [r5, #S_HOLD]
        cmp     r0, #0
        beq     reject
        cmp     r0, #250
        bhi     reject
        ldrb.w  r3, defaults + 4
        lsls    r3, r3, #31
        bmi     2f
        orrs    r1, r2                  @ no adaptive idle in this image: both must be 0
        bne     reject
        b       3f
2:      cmp     r1, r0
        blo     reject
        cmp     r1, #250
        bhi     reject
        cmp     r2, #25                 @ the nRF needs 22 empty reports to clear
        blo     reject
3:      add.w   r0, r5, #S_MAG
        adr     r1, limits
        movs    r2, #6
4:      vldmia  r0!, {s0}
        vldmia  r1!, {s1, s2}
        vcmpe.f32 s0, s1
        vmrs    apsr_nzcv, fpscr
        blt     reject                  @ also taken for NaN
        vcmpe.f32 s0, s2
        vmrs    apsr_nzcv, fpscr
        bgt     reject
        subs    r2, #1
        bne     4b
        movs    r7, #1                  @ status: values set
        b       commit
restore:
        movs    r2, #32
        adr     r1, defaults
        mov     r0, r5
        bl      memcpy
        movs    r7, #2                  @ status: flashed values restored
commit:                                 @ the DSP is not running here, so this is atomic for it
        movs    r2, #32
        mov     r1, r5
        mov     r0, r6
        bl      memcpy
        vldr    s0, [r6, #S_MAG]
        vldr    s1, [r6, #S_DEFAULTS + S_MAG]
        vsub.f32 s0, s0, s1
        add.w   r0, r6, #S_TABLE
        ldr     r1, table
        movs    r2, #TABLE_N
5:      vldmia  r0!, {s1}
        vadd.f32 s1, s1, s0
        vstmia  r1!, {s1}
        subs    r2, #1
        bne     5b
        movs    r1, #S_ACCEPTED
        b       6f
reject:
        movs    r1, #S_REJECTED
6:      strb    r7, [r6, #S_STATUS]
        ldrb    r0, [r6, r1]
        adds    r0, #1
        strb    r0, [r6, r1]
ack:
        pop     {r4, r5, r6, r7}
        ldr     r1, at_ae
        ldrd    r0, r1, [r1]
        b.w     send_short

@ ---- MG 0xAC. Mode 1 keeps the stock result. Mode 0 returns STATE in a 247-byte AT 0xAC.
live_readback:
        ldr     r1, ram
        ldrb    r0, [r1]                @ Mode 1 payload waits
        ldr     r2, mode
        ldrb    r3, [r2, #4]            @ Mode 1 requested
        orrs    r0, r3
        ldrb    r3, [r2, #5]            @ Mode 1 active
        orrs    r0, r3
        beq     1f
        b.w     stock_ac
1:      push    {r4, r5, r6, lr}
        ldr     r5, state
        add.w   r4, r5, #S_TX
        mov.w   r1, #256
        mov     r0, r4
        bl      memclr
        mov     r0, r5
        bl      crc16
        strh    r0, [r5, #S_CRC]
        ldr     r0, at_ac
        str     r0, [r4]
        movs    r2, #REPLY_LEN
        mov     r1, r5
        adds    r0, r4, #4
        bl      memcpy
        movs    r1, #0xf4
        mov     r0, r4
        bl      checksum
        strb.w  r0, [r4, #0xf4]
        movs    r0, #'\r'
        strb.w  r0, [r4, #0xf5]
        movs    r0, #'\n'
        strb.w  r0, [r4, #0xf6]
        movs    r1, #0xf7
        mov     r0, r4
        pop.w   {r4, r5, r6, lr}
        b.w     uart_tx

@ ---- CFAR threshold for each Mode 0 frame, in dB
live_cfar:
        ldr     r0, state
        vldr    s0, [r0, #S_CFAR]
        b.w     set_cfar_db

@ ---- Sleep after each report. The rule is the same as in adaptive_idle.s.
live_sleep:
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
2:      wfi                             @ SysTick ends each WFI after 1 ms or less
        ldrh.w  r1, [r2, #0x832]        @ UART5 RX ring count: a byte ends the sleep
        cbnz    r1, 3f
        subs    r0, #1
        bne     2b
3:      b.w     report_epilogue

@ ---- Short-TTC filter: replaces the loop 0x080107f2..0x080108c1.
@ In: r4 = track list, r5 = confirmed tracks. The set rule and its compares are as in stock.
@ Track: +0x11 misses, +0x18 flags (bit 5 = suppressed), +0x19 padding, +0x20 SNR,
@        +0x24 velocity, +0x4c range at confirmation.
ttc_filter:
        ldr     r3, ttc_params
        movs    r1, #0
        b       9f
1:      ldr     r2, [r4, #4]
        ldr.w   r0, [r2, r1, lsl #2]
        ldrb    r2, [r0, #0x18]
        vldr    s1, [r0, #0x20]
        vldr    s3, [r3, #S_SNR1]
        vldr    s4, [r3, #S_SNR2]
        vldr    s5, [r3, #S_SNR3]
        lsls.w  r12, r2, #26
        bmi     5f
        vldr    s0, [r0, #0x4c]
        vldr    s2, [r3, #S_TTC]
        vcmpe.f32 s0, s2
        vmrs    apsr_nzcv, fpscr
        bhs     8f
        vneg.f32 s0, s0
        vldr    s2, [r0, #0x24]
        vdiv.f32 s0, s0, s2             @ TTC
        vcmpe.f32 s1, s3
        vmrs    apsr_nzcv, fpscr
        bhs     2f
        vmov.f32 s2, #6.5
        vcmpe.f32 s0, s2
        vmrs    apsr_nzcv, fpscr
        blo     4f
2:      vcmpe.f32 s1, s4
        vmrs    apsr_nzcv, fpscr
        bhs     3f
        vmov.f32 s2, #5.0
        vcmpe.f32 s0, s2
        vmrs    apsr_nzcv, fpscr
        blo     4f
3:      vcmpe.f32 s1, s5
        vmrs    apsr_nzcv, fpscr
        bhs     8f
        vmov.f32 s2, #4.0
        vcmpe.f32 s0, s2
        vmrs    apsr_nzcv, fpscr
        bhs     8f
4:      orr     r2, r2, #0x20
        strh    r2, [r0, #0x18]         @ suppressed, clear-hit count = 0
        b       8f
@ Suppressed. Release it after CLEAR_HITS hits with an SNR that passes at any TTC.
5:      ldrb.w  r12, defaults + 4
        lsls.w  r12, r12, #30
        bpl     8f
        ldrb    r2, [r0, #0x11]
        cbnz    r2, 8f                  @ no echo in this frame: the SNR is old
        vcmpe.f32 s1, s3
        vmrs    apsr_nzcv, fpscr
        blt     6f
        vcmpe.f32 s1, s4
        vmrs    apsr_nzcv, fpscr
        blt     6f
        vcmpe.f32 s1, s5
        vmrs    apsr_nzcv, fpscr
        blt     6f
        ldrb    r2, [r0, #0x19]
        adds    r2, #1
        cmp     r2, #CLEAR_HITS
        blo     7f
        ldrb    r2, [r0, #0x18]
        bic     r2, r2, #0x20
        strh    r2, [r0, #0x18]
        b       8f
6:      movs    r2, #0
7:      strb    r2, [r0, #0x19]
8:      adds    r1, #1
9:      cmp     r1, r5
        blo     1b
        b.w     ttc_done

@ ---- CRC-16/IBM (poly 0xa001, init 0) of the 32 bytes at r0
crc16:
        movs    r1, #0
        movs    r2, #32
1:      ldrb    r3, [r0], #1
        eors    r1, r3
        movs    r3, #8
2:      lsrs    r1, r1, #1
        it      cs
        eorcs   r1, r1, #0xa000
        it      cs
        eorcs   r1, r1, #1
        subs    r3, #1
        bne     2b
        subs    r2, #1
        bne     1b
        mov     r0, r1
        bx      lr

        .p2align 2
state:  .word   STATE
table:  .word   TABLE
ram:    .word   0x20000000              @ [0] Mode 1 payload waits, [0x30] live tracks
mode:   .word   0x200028a8              @ [4] Mode 1 requested, [5] Mode 1 active
report: .word   0x200004ec              @ {seq, count, targets[]}
scr:    .word   0xe000ed10
at_ae:  .word   0x0800e2f4              @ stock short AT 0xAE
at_ac:  .word   0xf7ac5441              @ "AT", type 0xAC, length 247
magic:  .ascii  "TUN1"
limits: .float  -10.0, 6.0              @ mag_offset_db
        .float  12.0, 20.0              @ cfar_db
        .float  0.0, 200.0              @ ttc_range_m
        .float  0.0, 60.0               @ snr1_db
        .float  0.0, 60.0               @ snr2_db
        .float  0.0, 60.0               @ snr3_db
cave_end:

@ ==== HOOKS, and the stock labels that the cave uses, in address order ================
        .org    0x080067da - ORG, 0
hook_fft:                               @ was `bl arm_cfft_radix8by4_f32`
        nop
        nop
        .org    0x080075f6 - ORG, 0
memcpy:
        .org    0x08007728 - ORG, 0
memclr:
        .org    0x0800dc4a - ORG, 0
hook_init:                              @ was `bl radar_init`, in main
        bl      live_init
        .org    0x0800dc90 - ORG, 0
stock_ac:
        .org    0x0800dc9c - ORG, 0
radar_init:
        .org    0x0800dea0 - ORG, 0
hook_sleep:                             @ was the start of the 30 x 1 ms loop
        b.w     live_sleep
        .org    0x0800deb0 - ORG, 0
report_epilogue:
        .org    0x0800df94 - ORG, 0
uart_tx:
        .org    0x0800e000 - ORG, 0
checksum:
        .org    0x0800e17c - ORG, 0
hook_ae:                                @ was the load of the short AT 0xAE
        b.w     live_command
        nop
        .org    0x0800e182 - ORG, 0
send_short:
        .org    0x0800e2b8 - ORG, 0
hook_ac:                                @ was `bl stock_ac`
        bl      live_readback
        .org    0x0800f0e4 - ORG, 0
hook_cfar:                              @ was `bl set_cfar_db`, Mode 0 path
        bl      live_cfar
        .org    0x0800f95c - ORG, 0
set_cfar_db:
        .org    0x080107f2 - ORG, 0
hook_ttc:                               @ was `movs r1, #0; b` into the stock loop
        b.w     ttc_filter
        .org    0x080108c2 - ORG, 0
ttc_done:
        nop
