/* nRF52832 + SoftDevice S313 (FWID 0xD0) memory layout.
 *
 * Flash: 512 KiB. MBR 0x0-0x1000, S313 0x1000-0x26000, application from
 * 0x26000 (matches stock 0.116 and Magene's DFU init packet).
 * RAM: 64 KiB; S313 reserves 0x20000000-0x2000330B; stock app initial SP is
 * 0x20009688, so the app region is 0x20003310-0x20009688.
 *
 * App max size 0x52000 runs up to 0x78000, the standard nRF5 SDK secure
 * bootloader base for nRF52832 (verify against a device backup before using
 * BLE DFU or writing near the top of the region).
 */
ENTRY(Reset_Handler)

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x00026000, LENGTH = 0x00052000
  RAM   (rwx) : ORIGIN = 0x20003310, LENGTH = 0x00006378
}

_estack = ORIGIN(RAM) + LENGTH(RAM);   /* 0x20009688 */

SECTIONS
{
  .text :
  {
    KEEP(*(.isr_vector))
    *(.text*)
    *(.rodata*)
    . = ALIGN(4);
  } > FLASH

  .ARM.exidx :
  {
    *(.ARM.exidx*)
    . = ALIGN(4);
  } > FLASH

  _sidata = LOADADDR(.data);

  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data*)
    . = ALIGN(4);
    _edata = .;
  } > RAM AT > FLASH

  .bss (NOLOAD) :
  {
    . = ALIGN(4);
    _sbss = .;
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
  } > RAM

  /DISCARD/ :
  {
    *(.comment)
    *(.note*)
  }
}
