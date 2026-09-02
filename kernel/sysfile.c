


#include "types.h"
#include "param.h"
#include "proc.h"
#include "fs.h"
#include "defs.h"
#include "syscall.h"

int sys_open(struct trapframe *tf) {
  char path[MAX_PATH];
  int mode;
  if (sys_argstr(tf, 0, path, sizeof(path)) < 0 || sys_argint(tf, 1, &mode) < 0) return -1;
  struct proc *p = myproc();
  return p ? fs_open(p->cwd, path, mode) : -1;
}

int sys_close(struct trapframe *tf) {
  int fd;
  if (sys_argint(tf, 0, &fd) < 0) return -1;
  return fs_close(fd);
}

int sys_read(struct trapframe *tf) {
  int fd, n;
  uint64 addr;
  if (sys_argint(tf, 0, &fd) < 0 || sys_argaddr(tf, 1, &addr) < 0 || sys_argint(tf, 2, &n) < 0) return -1;
  if (n < 0 || n > 4096) return -1;
  char buf[4096];
  int got = fs_read(fd, buf, n);
  if (got < 0 || copyout(addr, buf, got) < 0) return -1;
  return got;
}

int sys_write(struct trapframe *tf) {
  int fd, n;
  uint64 addr;
  if (sys_argint(tf, 0, &fd) < 0 || sys_argaddr(tf, 1, &addr) < 0 || sys_argint(tf, 2, &n) < 0) return -1;
  if (n < 0 || n > 4096) return -1;
  char buf[4096];
  if (copyin(buf, addr, n) < 0) return -1;
  return fs_write(fd, buf, n);
}

int sys_fstat(struct trapframe *tf) {
  int fd;
  uint64 addr;
  if (sys_argint(tf, 0, &fd) < 0 || sys_argaddr(tf, 1, &addr) < 0) return -1;
  struct stat st;
  if (fs_fstat(fd, &st) < 0) return -1;
  return copyout(addr, &st, sizeof(st)) < 0 ? -1 : 0;
}

int sys_mkdir(struct trapframe *tf) {
  char path[MAX_PATH];
  struct proc *p = myproc();
  if (!p || sys_argstr(tf, 0, path, sizeof(path)) < 0) return -1;
  return fs_mkdir(p->cwd, path);
}

int sys_chdir(struct trapframe *tf) {
  char path[MAX_PATH];
  struct proc *p = myproc();
  if (!p || sys_argstr(tf, 0, path, sizeof(path)) < 0) return -1;
  return fs_chdir(p->cwd, path);
}

int sys_unlink(struct trapframe *tf) {
  char path[MAX_PATH];
  struct proc *p = myproc();
  if (!p || sys_argstr(tf, 0, path, sizeof(path)) < 0) return -1;
  return fs_unlink(p->cwd, path);
}

int sys_dup(struct trapframe *tf) {
  int fd;
  if (sys_argint(tf, 0, &fd) < 0) return -1;
  return fs_dup(fd);
}

int sys_pipe(struct trapframe *tf) {
  uint64 addr;
  if (sys_argaddr(tf, 0, &addr) < 0) return -1;
  int fds[2];
  if (fs_pipe(fds) < 0) return -1;
  return copyout(addr, fds, sizeof(fds)) < 0 ? -1 : 0;
}

int sys_readdir(struct trapframe *tf) {
  int fd, name_len;
  uint64 name_addr, type_addr, inum_addr;
  if (sys_argint(tf, 0, &fd) < 0 ||
      sys_argaddr(tf, 1, &name_addr) < 0 ||
      sys_argint(tf, 2, &name_len) < 0 ||
      sys_argaddr(tf, 3, &type_addr) < 0 ||
      sys_argaddr(tf, 4, &inum_addr) < 0) return -1;
  char name[MAX_NAME];
  int type = 0, inum = 0;
  int r = fs_readdir(fd, name, name_len < MAX_NAME ? name_len : MAX_NAME, &type, &inum);
  if (r <= 0) return r;
  if (copyout(name_addr, name, (int)strlen(name) + 1) < 0) return -1;
  if (copyout(type_addr, &type, sizeof(type)) < 0) return -1;
  if (copyout(inum_addr, &inum, sizeof(inum)) < 0) return -1;
  return 1;
}
