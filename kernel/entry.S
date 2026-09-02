



.section .text.entry
.globl _entry
.type _entry, @function
_entry:
  la sp, boot_stack_top
  call start
1:
  wfi
  j 1b

.section .bss
.align 12
boot_stack:
  .space 16384
boot_stack_top:
