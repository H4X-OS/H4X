


#include "user.h"

int cmd_ls(const char *path) {
  const char *p = path && path[0] ? path : ".";
  int fd = open(p, O_RDONLY);
  if (fd < 0) { uprintf("ls: cannot open %s\n", p); return -1; }
  char name[MAX_NAME];
  int type = 0, inum = 0;
  while (readdir(fd, name, sizeof(name), &type, &inum) > 0) {
    uprintf("%s", name);
    if (type == FS_DIR) uputs("/");
    uputs("  ");
  }
  uputs("\n");
  close(fd);
  return 0;
}
