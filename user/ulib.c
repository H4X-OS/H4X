


#include "user.h"
#include "../kernel/stdarg.h"

static long usyscall(long n, long a0, long a1, long a2, long a3, long a4) {
  register long r0 asm("a0") = a0;
  register long r1 asm("a1") = a1;
  register long r2 asm("a2") = a2;
  register long r3 asm("a3") = a3;
  register long r4 asm("a4") = a4;
  register long r7 asm("a7") = n;
  asm volatile("ecall"
               : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4)
               : "r"(r7) : "memory");
  return r0;
}

int fork(void) { return (int)usyscall(SYS_fork, 0, 0, 0, 0, 0); }
void exit(int status) { (void)usyscall(SYS_exit, status, 0, 0, 0, 0); }
int wait(int *status) { return (int)usyscall(SYS_wait, (long)status, 0, 0, 0, 0); }
int kill(int pid) { return (int)usyscall(SYS_kill, pid, 0, 0, 0, 0); }
int exec(const char *name) { return (int)usyscall(SYS_exec, (long)name, 0, 0, 0, 0); }
int getpid(void) { return (int)usyscall(SYS_getpid, 0, 0, 0, 0, 0); }
int getppid(void) { return (int)usyscall(SYS_getppid, 0, 0, 0, 0, 0); }
int sleep(int ticks) { return (int)usyscall(SYS_sleep, ticks, 0, 0, 0, 0); }
int enter_child(int child_pid) {
  return (int)usyscall(SYS_enter_child, child_pid, 0, 0, 0, 0);
}
int leave_child(int parent_pid) {
  return (int)usyscall(SYS_leave_child, parent_pid, 0, 0, 0, 0);
}
int open(const char *path, int mode) { return (int)usyscall(SYS_open, (long)path, mode, 0, 0, 0); }
int close(int fd) { return (int)usyscall(SYS_close, fd, 0, 0, 0, 0); }
int read(int fd, void *buf, int n) { return (int)usyscall(SYS_read, fd, (long)buf, n, 0, 0); }
int write(int fd, const void *buf, int n) { return (int)usyscall(SYS_write, fd, (long)buf, n, 0, 0); }
int fstat(int fd, struct stat *st) { return (int)usyscall(SYS_fstat, fd, (long)st, 0, 0, 0); }
int mkdir(const char *path) { return (int)usyscall(SYS_mkdir, (long)path, 0, 0, 0, 0); }
int chdir(const char *path) { return (int)usyscall(SYS_chdir, (long)path, 0, 0, 0, 0); }
int unlink(const char *path) { return (int)usyscall(SYS_unlink, (long)path, 0, 0, 0, 0); }
int dup(int fd) { return (int)usyscall(SYS_dup, fd, 0, 0, 0, 0); }
int pipe(int fds[2]) { return (int)usyscall(SYS_pipe, (long)fds, 0, 0, 0, 0); }
int readdir(int fd, char *name, int name_len, int *type, int *inum) {
  return (int)usyscall(SYS_readdir, fd, (long)name, name_len, (long)type, (long)inum);
}
int ps(struct uproc *rows, int max) { return (int)usyscall(SYS_ps, (long)rows, max, 0, 0, 0); }
int pwd(char *buf, int max) { (void)max; return (int)usyscall(SYS_pwd, (long)buf, 0, 0, 0, 0); }
int uptime(void) { return (int)usyscall(SYS_uptime, 0, 0, 0, 0, 0); }

int ustrlen(const char *s) {
  int n = 0; while (s && s[n]) n++; return n;
}

int ustrcmp(const char *a, const char *b) {
  while (*a && *a == *b) { a++; b++; }
  return (uint8)*a - (uint8)*b;
}

int atoi(const char *s) {
  int sign = 1, n = 0;
  if (!s) return 0;
  if (*s == '-') { sign = -1; s++; }
  while (*s >= '0' && *s <= '9') n = n * 10 + (*s++ - '0');
  return sign * n;
}

void uputs(const char *s) {
  if (s) write(1, s, ustrlen(s));
}

void uputint(int x) {
  char b[24]; int i = 0;
  if (x == 0) { write(1, "0", 1); return; }
  if (x < 0) { write(1, "-", 1); x = -x; }
  while (x) { b[i++] = (char)('0' + x % 10); x /= 10; }
  while (i) write(1, &b[--i], 1);
}

void uprintf(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  for (const char *p = fmt; *p; p++) {
    if (*p != '%') { write(1, p, 1); continue; }
    p++;
    if (*p == 's') uputs(va_arg(ap, const char *));
    else if (*p == 'd') uputint(va_arg(ap, int));
    else if (*p == 'c') { char c = (char)va_arg(ap, int); write(1, &c, 1); }
    else if (*p == '%') write(1, "%", 1);
  }
  va_end(ap);
}
