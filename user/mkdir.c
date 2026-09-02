
#include "user.h"
int cmd_mkdir(const char *path) {
  if (!path || mkdir(path) < 0) { uprintf("mkdir: cannot create %s\n", path ? path : "(null)"); return -1; }
  return 0;
}
