


#include "types.h"

void *memset(void *dst, int c, size_t n) {
  uint8 *d = (uint8 *)dst;
  for (size_t i = 0; i < n; i++) d[i] = (uint8)c;
  return dst;
}

void *memcpy(void *dst, const void *src, size_t n) {
  uint8 *d = (uint8 *)dst;
  const uint8 *s = (const uint8 *)src;
  for (size_t i = 0; i < n; i++) d[i] = s[i];
  return dst;
}

void *memmove(void *dst, const void *src, size_t n) {
  uint8 *d = (uint8 *)dst;
  const uint8 *s = (const uint8 *)src;
  if (d < s) return memcpy(dst, src, n);
  while (n--) d[n] = s[n];
  return dst;
}

int memcmp(const void *a, const void *b, size_t n) {
  const uint8 *x = a, *y = b;
  for (size_t i = 0; i < n; i++) if (x[i] != y[i]) return x[i] < y[i] ? -1 : 1;
  return 0;
}

size_t strlen(const char *s) {
  size_t n = 0;
  while (s && s[n]) n++;
  return n;
}

int strcmp(const char *a, const char *b) {
  while (*a && *a == *b) { a++; b++; }
  return (uint8)(*a) - (uint8)(*b);
}

int strncmp(const char *a, const char *b, size_t n) {
  for (size_t i = 0; i < n; i++) {
    if (a[i] != b[i] || !a[i] || !b[i]) return (uint8)a[i] - (uint8)b[i];
  }
  return 0;
}

char *strcpy(char *dst, const char *src) {
  char *p = dst;
  while ((*p++ = *src++) != 0) {}
  return dst;
}

char *strncpy(char *dst, const char *src, size_t n) {
  size_t i = 0;
  for (; i < n && src[i]; i++) dst[i] = src[i];
  for (; i < n; i++) dst[i] = 0;
  return dst;
}
