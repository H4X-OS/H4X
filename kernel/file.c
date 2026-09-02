


#include "types.h"
#include "param.h"
#include "file.h"
#include "spinlock.h"
#include "defs.h"

static struct filedesc files[NOFILE];
static struct spinlock file_lock;

void fileinit(void) {
  initlock(&file_lock, "file");
  memset(files, 0, sizeof(files));
  files[0].used = files[1].used = files[2].used = 1;
  files[0].kind = files[1].kind = files[2].kind = FD_CONSOLE;
  files[0].ref = files[1].ref = files[2].ref = 1;
}

int file_alloc(int inode_index, int flags) {
  acquire(&file_lock);
  for (int i = 3; i < NOFILE; i++) {
    if (!files[i].used) {
      files[i].used = 1;
      files[i].kind = FD_INODE;
      files[i].ref = 1;
      files[i].inode_index = inode_index;
      files[i].offset = 0;
      files[i].flags = flags;
      release(&file_lock);
      return i;
    }
  }
  release(&file_lock);
  return -1;
}

int file_alloc_pipe(int pipe_index, int flags) {
  acquire(&file_lock);
  for (int i = 3; i < NOFILE; i++) {
    if (!files[i].used) {
      files[i].used = 1;
      files[i].kind = FD_PIPE;
      files[i].ref = 1;
      files[i].inode_index = pipe_index;
      files[i].offset = 0;
      files[i].flags = flags;
      release(&file_lock);
      return i;
    }
  }
  release(&file_lock);
  return -1;
}

int file_close(int fd) {
  if (fd < 0 || fd >= NOFILE) return -1;
  acquire(&file_lock);
  if (!files[fd].used) {
    release(&file_lock);
    return -1;
  }
  if (--files[fd].ref <= 0 && fd >= 3) files[fd].used = 0;
  release(&file_lock);
  return 0;
}

int file_dup(int fd) {
  if (fd < 0 || fd >= NOFILE) return -1;
  acquire(&file_lock);
  if (!files[fd].used) {
    release(&file_lock);
    return -1;
  }
  for (int i = 3; i < NOFILE; i++) {
    if (!files[i].used) {
      files[i] = files[fd];
      files[i].used = 1;
      files[i].ref = 1;
      release(&file_lock);
      return i;
    }
  }
  release(&file_lock);
  return -1;
}

struct filedesc *file_get(int fd) {
  if (fd < 0 || fd >= NOFILE || !files[fd].used) return NULL;
  return &files[fd];
}
