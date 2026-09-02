


.section .text
.globl user_entry
.type user_entry, @function
user_entry:
  call user_main
1:
  wfi
  j 1b
