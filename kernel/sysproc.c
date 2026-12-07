


#include "types.h"
#include "param.h"
#include "proc.h"
#include "defs.h"
#include "syscall.h"

int sys_fork(struct trapframe *tf) { (void)tf; return forkproc(); }

int sys_exit(struct trapframe *tf) {
  int status;
  if (sys_argint(tf, 0, &status) < 0) status = -1;
  struct proc *p = myproc();
  int is_root_shell = p && p->parent_pid == 1 && !strcmp(p->name, "sh");
  exitproc(status);
  if (is_root_shell) qemu_shutdown();
  return 0;
}

int sys_wait(struct trapframe *tf) {
  uint64 addr;
  if (sys_argaddr(tf, 0, &addr) < 0) return -1;
  int status = 0;
  int pid = waitproc(&status);
  if (pid >= 0 && copyout(addr, &status, sizeof(status)) < 0) return -1;
  return pid;
}


int sys_waitpid(struct trapframe *tf) {
  int id;
  uint64 addr;
  int status = 0;
  if (sys_argint(tf, 0, &id) < 0) return -1;
  if (sys_argaddr(tf, 1, &addr) < 0) return -1;
  int pid = waitpidproc(id, &status);
  if (pid >= 0 && copyout(addr, &status, sizeof(status)) < 0) return -1;

  return pid;
}


int sys_kill(struct trapframe *tf) {
  int pid;
  if (sys_argint(tf, 0, &pid) < 0) return -1;
  return killproc(pid);
}

int sys_exec(struct trapframe *tf) {
  char name[MAX_NAME];
  if (sys_argstr(tf, 0, name, sizeof(name)) < 0) return -1;
  return execproc(name);
}

int sys_getpid(struct trapframe *tf) {
  (void)tf;
  struct proc *p = myproc();
  return p ? p->pid : -1;
}

int sys_getppid(struct trapframe *tf) {
    (void)tf;
    struct proc *p = myproc();
    return p ? p->parent_pid : -1;
}

int sys_sleep(struct trapframe *tf) {
  int n;
  if (sys_argint(tf, 0, &n) < 0) return -1;
  sleep_ticks(n);
  return 0;
}

int sys_ps(struct trapframe *tf) {

  uint64 addr;
  int max;
  if (sys_argaddr(tf, 0, &addr) < 0 || sys_argint(tf, 1, &max) < 0) return -1;
  if (max > NPROC) max = NPROC;
  struct uproc rows[NPROC];
  int n = proc_snapshot(rows, max);
  if (n < 0 || copyout(addr, rows, n * (int)sizeof(rows[0])) < 0) return -1;
  return n;
}

int sys_pwd(struct trapframe *tf) {
  uint64 addr;
  struct proc *p = myproc();
  if (!p || sys_argaddr(tf, 0, &addr) < 0) return -1;
  int len = (int)strlen(p->cwd) + 1;
  return copyout(addr, p->cwd, len) < 0 ? -1 : len;
}

int sys_uptime(struct trapframe *tf) {
  (void)tf;
  return (int)ticks_now();
}

int sys_enter_child(struct trapframe *tf) {
  int child_pid;
  if (sys_argint(tf, 0, &child_pid) < 0) return -1;
  return enter_childproc(child_pid);
}

int sys_leave_child(struct trapframe *tf) {
  int parent_pid;
  if (sys_argint(tf, 0, &parent_pid) < 0) return -1;
  return leave_childproc(parent_pid);
}
