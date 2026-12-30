/* AT32F403A application for the L508 AT32 bootloader (app base 0x08005000).
 *
 * FLASH: 133,128 bytes, the size of stock 0.112. A larger image was never seen on this path.
 * RAM:   only the low 96 KB. This works in the 96 KB and in the 224 KB EOPB0 mode, so this
 *        firmware never has to read or write the option bytes. Stock needs 224 KB.
 * Vector words 0 and 1 are the same as in stock (0x20026FD8, 0x0800531D), so a vector check
 * in the bootloader gives the same result. Reset_Handler then loads its own stack pointer.
 * The stack is at the bottom of RAM: an overflow gives a fault, not silent corruption.
 */
ENTRY(Reset_Handler)

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08005000, LENGTH = 133128
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 96K
}

_stack_size = 0x2000;

SECTIONS
{
  .isr_vector 0x08005000 : { KEEP(*(.isr_vector)) } > FLASH
  .ident 0x080051A0 : { KEEP(*(.ident)) } > FLASH
  .reset 0x0800531C : { KEEP(*(.reset)) } > FLASH

  .text : { . = ALIGN(4); *(.text*) *(.rodata*) . = ALIGN(4); } > FLASH
  /DISCARD/ : { *(.ARM.exidx*) *(.comment) *(.note*) }

  .stack (NOLOAD) : { _sstack = .; . += _stack_size; . = ALIGN(8); _estack = .; } > RAM

  .data : { . = ALIGN(4); _sdata = .; *(.data*) . = ALIGN(4); _edata = .; } > RAM AT > FLASH
  _sidata = LOADADDR(.data);

  .bss (NOLOAD) : { . = ALIGN(8); _sbss = .; *(.bss*) *(COMMON) . = ALIGN(4); _ebss = .; } > RAM
}
ASSERT((Reset_Handler & ~1) == 0x0800531C, "Reset_Handler moved")
