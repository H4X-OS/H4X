
#include "user.h"
int cmd_cat(const char *path) {
  if (!path) return -1;
  int fd = open(path, O_RDONLY);
  if (fd < 0) { uprintf("cat: cannot open %s\n", path); return -1; }
  char buf[128];
  int n;
  while ((n = read(fd, buf, sizeof(buf))) > 0) write(1, buf, n);
  close(fd);
  return 0;
}
