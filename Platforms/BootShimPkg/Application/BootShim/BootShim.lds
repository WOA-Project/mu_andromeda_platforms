ENTRY(_Start)

SECTIONS
{
  . = 0x0;

  .text : ALIGN(8) {
    *(.text.startup)
    *(.text .text.*)
  }

  .rodata : ALIGN(8) {
    *(.rodata .rodata.*)
    *(.got .got.*)
  }

  .data : ALIGN(8) {
    *(.data .data.*)
  }

  .bss (NOLOAD) : ALIGN(16) {
    __bss_start = .;
    *(.bss .bss.*)
    *(COMMON)
    . = ALIGN(16);
    __bss_end = .;
  }

  /* 16 KB temporary stack right after .bss */
  . = ALIGN(16);
  . += 0x4000;
  __stack_top = .;
}