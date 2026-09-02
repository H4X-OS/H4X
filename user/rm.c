
#include "user.h"
int cmd_rm(const char *path) {
  if (!path || unlink(path) < 0) { uprintf("rm: cannot remove %s\n", path ? path : "(null)"); return -1; }
  return 0;
}
