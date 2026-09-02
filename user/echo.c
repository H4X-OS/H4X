
#include "user.h"
int cmd_echo(char **argv, int argc) {
  for (int i = 1; i < argc; i++) {
    if (i > 1) uputs(" ");
    uputs(argv[i]);
  }
  uputs("\n");
  return 0;
}
