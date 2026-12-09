
#include "user.h"

uint8 user_stack[8192] __attribute__((aligned(16)));
uint8 user_stack_top[1] __attribute__((aligned(16)));

void user_main(void) {
  uputs("\nH4X user space online.\n");

  uputs("init: starting interactive shell (pid ");
  uputint(getpid());
  uputs(")\n");

  uputs("init: parent pid = ");
  uputint(getppid());
  uputs("\n");

  sh_main();
  exit(0);
  for (;;) asm volatile("wfi");
}
