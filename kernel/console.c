


#include "types.h"
#include "defs.h"

void consoleinit(void) {
  uartinit();
}

int consoleread(void *dst, int n) {
  if (!dst || n <= 0) return -1;
  int got = 0;
  char *out = (char *)dst;
  while (got < n) {
    int c = uartgetc();
    if (c < 0) continue;
    out[got++] = (char)c;
    if (c == '\n' || c == 4) break;
  }
  return got;
}

int consolewrite(const void *src, int n) {
  if (!src || n < 0) return -1;
  const char *p = (const char *)src;
  for (int i = 0; i < n; i++) {
    if (p[i] == '\n') uartputc('\r');
    uartputc(p[i]);
  }
  return n;
}
