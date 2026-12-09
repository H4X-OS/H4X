


#ifndef H4X_PROC_H
#define H4X_PROC_H

#include "types.h"
#include "param.h"
#include "spinlock.h"
#include "trap.h"

enum procstate { P_UNUSED, P_USED, P_SLEEPING, P_RUNNABLE, P_RUNNING, P_ZOMBIE };

struct proc {
  struct spinlock lock;
  int pid;
  int parent_pid;
  enum procstate state;
  int killed;
  int exit_status;
  char name[MAX_NAME];
  char cwd[MAX_PATH];
  struct trapframe *tf;
};

struct uproc {
  int pid;
  int state;
  int parent_pid;
  int exit_status;
  char name[MAX_NAME];
};

void procinit(void);
struct proc *myproc(void);
int allocproc(const char *name);
int forkproc(void);






int enter_childproc(int child_pid);
int leave_childproc(int parent_pid);
int execproc(const char *name);
void exitproc(int status);
int waitproc(int *status);
int waitpidproc(int id, int *status);
int killproc(int pid);
int proc_snapshot(struct uproc *dst, int max);
void scheduler(void);
const char *procstatename(int state);

#endif
