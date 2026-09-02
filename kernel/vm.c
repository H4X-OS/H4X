



#include "types.h"
#include "memlayout.h"
#include "defs.h"

void kvminit(void) {
  kprintf("[vm] bare identity mapping enabled; Sv39 is an extension point\n");
}

static int user_range(uint64 addr, int len) {
  if (len < 0) return 0;
  if (addr < USERSTART) return 0;
  if (addr > USERSTOP) return 0;
  if ((uint64)len > USERSTOP - addr) return 0;
  return 1;
}

int copyin(void *dst, uint64 src, int len) {
  if (!dst || !user_range(src, len)) return -1;
  memcpy(dst, (const void *)src, (size_t)len);
  return 0;
}

int copyout(uint64 dst, const void *src, int len) {
  if (!src || !user_range(dst, len)) return -1;
  memcpy((void *)dst, src, (size_t)len);
  return 0;
}

int copyinstr(char *dst, uint64 src, int max) {
  if (!dst || max <= 0 || !user_range(src, 1)) return -1;
  for (int i = 0; i < max; i++) {
    if (!user_range(src + (uint64)i, 1)) return -1;
    dst[i] = ((const char *)src)[i];
    if (dst[i] == 0) return 0;
  }
  dst[max - 1] = 0;
  return -1;
}
