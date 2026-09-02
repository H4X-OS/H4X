


#include "types.h"
#include "param.h"
#include "spinlock.h"
#include "file.h"
#include "defs.h"

struct kpipe {
  int used;
  int rpos;
  int wpos;
  char data[256];
  struct spinlock lock;
};

static struct kpipe pipes[MAX_PIPES];

void pipeinit(void) {
  for (int i = 0; i < MAX_PIPES; i++) {
    pipes[i].used = 0;
    initlock(&pipes[i].lock, "pipe");
  }
}

int pipe_create(int fds[2]) {
  if (!fds) return -1;
  for (int i = 0; i < MAX_PIPES; i++) {
    if (!pipes[i].used) {
      pipes[i].used = 1;
      pipes[i].rpos = pipes[i].wpos = 0;
      int r = file_alloc_pipe(i, 0);
      int w = file_alloc_pipe(i, 1);
      if (r < 0 || w < 0) return -1;
      fds[0] = r; fds[1] = w;
      return 0;
    }
  }
  return -1;
}

int pipe_read(int index, void *dst, int n) {
  if (index < 0 || index >= MAX_PIPES || !dst || n < 0) return -1;
  struct kpipe *p = &pipes[index];
  acquire(&p->lock);
  int count = 0;
  char *out = dst;
  while (count < n && p->rpos < p->wpos) out[count++] = p->data[p->rpos++ % 256];
  release(&p->lock);
  return count;
}

int pipe_write(int index, const void *src, int n) {
  if (index < 0 || index >= MAX_PIPES || !src || n < 0) return -1;
  struct kpipe *p = &pipes[index];
  acquire(&p->lock);
  const char *in = src;
  int count = 0;
  while (count < n && p->wpos - p->rpos < 256) p->data[p->wpos++ % 256] = in[count++];
  release(&p->lock);
  return count;
}
