@ Vector table and reset code. Thumb-2, Cortex-M4F.
        .syntax unified
        .cpu    cortex-m4
        .fpu    fpv4-sp-d16
        .thumb

        .section .isr_vector, "a", %progbits
        .word   0x20026FD8              @ stock value, for a possible bootloader check only
        .word   Reset_Handler
        .word   Fault_Handler       @ NMI
        .word   Fault_Handler       @ HardFault
        .word   Fault_Handler       @ MemManage
        .word   Fault_Handler       @ BusFault
        .word   Fault_Handler       @ UsageFault
        .word   0, 0, 0, 0
        .word   Fault_Handler       @ SVC (not used)
        .word   Fault_Handler       @ DebugMon (not used)
        .word   0
        .word   Fault_Handler       @ PendSV (not used)
        .word   SysTick_Handler
        .rept   11
        .word   Fault_Handler
        .endr
        .word   DMA1_Channel1_IRQHandler        @ IRQ 11
        .rept   41
        .word   Fault_Handler
        .endr
        .word   UART5_IRQHandler                @ IRQ 53
        .rept   26
        .word   Fault_Handler
        .endr

@ Identity block. Easy to find in a hex dump of the image.
        .section .ident, "a", %progbits
        .ascii  "OPEN-AT32 L508 clean-room radar app\0"
        .balign 4

        .section .reset, "ax", %progbits
        .global Reset_Handler
        .type   Reset_Handler, %function
Reset_Handler:
        cpsid   i
        ldr     r0, =_estack
        msr     msp, r0
        movs    r0, #0
        msr     control, r0             @ privileged, MSP: the bootloader state is not known
        msr     basepri, r0
        isb
        cpsie   f                       @ clear FAULTMASK

        ldr     r0, =0xE000ED08         @ VTOR first: from here each fault goes to recovery
        ldr     r1, =0x08005000
        str     r1, [r0]
        ldr     r0, =0xE000ED88         @ CPACR: FPU on
        ldr     r1, [r0]
        orr     r1, r1, #0x00F00000
        str     r1, [r0]
        dsb
        isb

        ldr     r0, =_sidata            @ .data
        ldr     r1, =_sdata
        ldr     r2, =_edata
1:      cmp     r1, r2
        ittt    lo
        ldrlo   r3, [r0], #4
        strlo   r3, [r1], #4
        blo     1b
        ldr     r1, =_sbss              @ .bss
        ldr     r2, =_ebss
        movs    r3, #0
2:      cmp     r1, r2
        itt     lo
        strlo   r3, [r1], #4
        blo     2b
        bl      main
        b       Fault_Handler           @ main never returns
        .ltorg
        .size   Reset_Handler, . - Reset_Handler

@ Each fault and each unexpected interrupt ends here. The stack can be bad, so load a new
@ one before the first push. fault_recover writes TAGM and resets into the bootloader.
        .text
        .global Fault_Handler
        .type   Fault_Handler, %function
Fault_Handler:
        cpsid   i
        ldr     r0, =_estack
        msr     msp, r0
        b       fault_recover
        .ltorg
        .size   Fault_Handler, . - Fault_Handler
