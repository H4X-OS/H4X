/* H4X kernel/kernel.ld - linker layout for QEMU virt direct boot. */
OUTPUT_ARCH(riscv)
ENTRY(_entry)

SECTIONS
{
  . = 0x80000000;
  .text : ALIGN(4) {
    *(.text.entry)
    *(.text .text.*)
  }
  .rodata : ALIGN(16) {
    *(.rodata .rodata.*)
  }
  .data : ALIGN(16) {
    *(.data .data.*)
  }
  .bss : ALIGN(4096) {
    *(.bss .bss.* COMMON)
  }
  _end = .;
}
