  .syntax unified
  .thumb

  .section .isr_vector, "a", %progbits
  .global g_vectors
  .type g_vectors, %object
g_vectors:
  .word _estack
  .word Reset_Handler
  .rept 62
  .word Default_Handler
  .endr
  .size g_vectors, . - g_vectors

  .section .text.Reset_Handler, "ax", %progbits
  .global Reset_Handler
  .type Reset_Handler, %function
Reset_Handler:
  /* Copy .data from flash load address to RAM */
  ldr r0, =_sdata
  ldr r1, =_edata
  ldr r2, =_sidata
1:
  cmp r0, r1
  bhs 2f
  ldr r3, [r2], #4
  str r3, [r0], #4
  b 1b
2:
  /* Zero .bss */
  ldr r0, =_sbss
  ldr r1, =_ebss
  movs r2, #0
3:
  cmp r0, r1
  bhs 4f
  str r2, [r0], #4
  b 3b
4:
  /* Application vector table lives at 0x26000. Set VTOR before enabling
   * interrupts; the MBR/SoftDevice may already have done this. */
  ldr r0, =0xE000ED08
  ldr r1, =0x00026000
  str r1, [r0]
  dsb
  isb
  bl main
5:
  b 5b
  .size Reset_Handler, . - Reset_Handler

  .section .text.Default_Handler, "ax", %progbits
  .global Default_Handler
  .type Default_Handler, %function
Default_Handler:
  b Default_Handler
  .size Default_Handler, . - Default_Handler
