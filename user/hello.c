
#include "user.h"

int cmd_hello(char **argv, int argc) {
  (void)argv;
  if (argc > 1) {
    uprintf("hello, %s\n", argv[1]);
    return 0;
  }
  uputs("hello from a C program inside H4X\n");
  return 0;
}
