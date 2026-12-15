/* NanoVNA-F v1 STM32F103VE. Vendor bootloader FLASH_APP_SIZE=0x28000.
 * Application 0x08010000..0x08037FFF. Leave 0x08038000..0x0803BFFF unused.
 * Existing DipStick settings/calibration at 0x0803C000 and above are unchanged.
 * Do not expand this region to make a build fit. */
MEMORY {
  FLASH (rx)  : ORIGIN = 0x08010000, LENGTH = 160K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}
_estack = ORIGIN(RAM) + LENGTH(RAM);
SECTIONS {
  .isr_vector : { KEEP(*(.isr_vector)) } > FLASH
  .text : { *(.text*) *(.rodata*) . = ALIGN(4); } > FLASH
  _sidata = LOADADDR(.data);
  .data : { _sdata = .; *(.data*) . = ALIGN(4); _edata = .; } > RAM AT > FLASH
  .bss  : { _sbss = .; *(.bss*) *(COMMON) . = ALIGN(4); _ebss = .; } > RAM
}
ASSERT(_estack - _ebss >= 6K, "less than 6 KB left for the stack")
