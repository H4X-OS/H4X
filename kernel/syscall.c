




#include "types.h"
#include "trap.h"
#include "defs.h"
#include "syscall.h"

int sys_fork(struct trapframe *);
int sys_exit(struct trapframe *);
int sys_wait(struct trapframe *);
int sys_kill(struct trapframe *);
int sys_exec(struct trapframe *);
int sys_getpid(struct trapframe *);
int sys_sleep(struct trapframe *);
int sys_open(struct trapframe *);
int sys_close(struct trapframe *);
int sys_read(struct trapframe *);
int sys_write(struct trapframe *);
int sys_fstat(struct trapframe *);
int sys_mkdir(struct trapframe *);
int sys_chdir(struct trapframe *);
int sys_unlink(struct trapframe *);
int sys_dup(struct trapframe *);
int sys_pipe(struct trapframe *);
int sys_readdir(struct trapframe *);
int sys_ps(struct trapframe *);
int sys_pwd(struct trapframe *);
int sys_uptime(struct trapframe *);
int sys_enter_child(struct trapframe *);
int sys_leave_child(struct trapframe *);
int sys_getppid(struct trapframe *);
int sys_waitpid(struct trapframe *);


static int (*handlers[NSYSCALL])(struct trapframe *) = {
  [SYS_fork] = sys_fork, [SYS_exit] = sys_exit, [SYS_wait] = sys_wait,
  [SYS_kill] = sys_kill, [SYS_exec] = sys_exec, [SYS_getpid] = sys_getpid,
  [SYS_sleep] = sys_sleep, [SYS_open] = sys_open, [SYS_close] = sys_close,
  [SYS_read] = sys_read, [SYS_write] = sys_write, [SYS_fstat] = sys_fstat,
  [SYS_mkdir] = sys_mkdir, [SYS_chdir] = sys_chdir, [SYS_unlink] = sys_unlink,
  [SYS_dup] = sys_dup, [SYS_pipe] = sys_pipe, [SYS_readdir] = sys_readdir,
  [SYS_ps] = sys_ps, [SYS_pwd] = sys_pwd, [SYS_uptime] = sys_uptime,
  [SYS_enter_child] = sys_enter_child, [SYS_leave_child] = sys_leave_child,
  [SYS_getppid] = sys_getppid, [SYS_waitpid] = sys_waitpid,
};

static uint64 arg(struct trapframe *tf, int n) {
  switch (n) {
    case 0: return tf->a0; case 1: return tf->a1; case 2: return tf->a2;
    case 3: return tf->a3; case 4: return tf->a4; case 5: return tf->a5;
  }
  return 0;
}

int sys_argint(struct trapframe *tf, int n, int *out) {
  if (!tf || !out || n < 0 || n > 5) return -1;
  *out = (int)arg(tf, n);
  return 0;
}

int sys_argaddr(struct trapframe *tf, int n, uint64 *out) {
  if (!tf || !out || n < 0 || n > 5) return -1;
  *out = arg(tf, n);
  return 0;
}

int sys_argstr(struct trapframe *tf, int n, char *buf, int max) {
  uint64 addr;
  if (sys_argaddr(tf, n, &addr) < 0) return -1;
  return copyinstr(buf, addr, max);
}

void syscall(struct trapframe *tf) {
  int num = (int)tf->a7;
  if (num > 0 && num < NSYSCALL && handlers[num]) tf->a0 = (uint64)handlers[num](tf);
  else {
    kprintf("[syscall] unknown number %d\n", num);
    tf->a0 = (uint64)-1;
  }
}
