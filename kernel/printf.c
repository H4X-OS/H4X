


#include "types.h"
#include "defs.h"
#include "riscv.h"
#include "stdarg.h"

static void print_uint(uint64 x, int base, int sign) {
  char buf[32];
  int i = 0;
  if (sign && (int64)x < 0) {
    uartputc('-');
    x = (uint64)(-(int64)x);
  }
  if (x == 0) { uartputc('0'); return; }
  while (x) {
    int d = x % (uint64)base;
    buf[i++] = (char)(d < 10 ? '0' + d : 'a' + d - 10);
    x /= (uint64)base;
  }
  while (i--) uartputc(buf[i]);
}

void kprintf(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  for (const char *p = fmt; *p; p++) {
    if (*p != '%') { uartputc(*p); continue; }
    p++;
    if (*p == 's') {
      const char *s = va_arg(ap, const char *);
      if (!s) s = "(null)";
      while (*s) uartputc(*s++);
    } else if (*p == 'd') {
      print_uint((uint64)va_arg(ap, int64), 10, 1);
    } else if (*p == 'x') {
      print_uint(va_arg(ap, uint64), 16, 0);
    } else if (*p == 'c') {
      uartputc(va_arg(ap, int));
    } else if (*p == '%') {
      uartputc('%');
    } else {
      uartputc('%'); uartputc(*p);
    }
  }
  va_end(ap);
}

void panic(const char *msg) {
  kprintf("\nH4X panic: %s\n", msg);
  intr_off();
  for (;;) asm volatile("wfi");
}
