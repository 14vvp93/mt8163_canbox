/* Link-only candidate. Not a deployment memory map. */
ENTRY(Reset_Handler)
MEMORY {
 FLASH (rx) : ORIGIN = 0x08002800, LENGTH = 114K
 RAM (rwx) : ORIGIN = 0x20000000, LENGTH = 8K
}
__stack_top = ORIGIN(RAM) + LENGTH(RAM);
SECTIONS {
 .vectors : { KEEP(*(.vectors)) } > FLASH
 .text : { *(.text*) *(.rodata*) . = ALIGN(4); } > FLASH
 .data : { . = ALIGN(4); __data_start = .; *(.data*) . = ALIGN(4); __data_end = .; } > RAM AT> FLASH
 __data_load = LOADADDR(.data);
 .bss (NOLOAD) : { . = ALIGN(4); __bss_start = .; *(.bss*) *(COMMON) . = ALIGN(4); __bss_end = .; } > RAM
 /DISCARD/ : { *(.comment*) *(.note*) }
 ASSERT(LOADADDR(.data) + SIZEOF(.data) <= 0x0801F000, "Reserved flash overlap")
 ASSERT(__bss_end + 2048 <= __stack_top, "Insufficient reserved stack")
 ASSERT(ADDR(.vectors) == 0x08002800, "Incorrect application vector base")
 ASSERT(SIZEOF(.vectors) == 512, "Incorrect vector table size")
}
