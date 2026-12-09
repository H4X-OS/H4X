


#include "types.h"
#include "param.h"
#include "proc.h"
#include "defs.h"

extern void user_main(void);
extern uint8 user_stack[];
extern uint8 user_stack_top[];

static struct proc ptable[NPROC];
static struct spinlock ptable_lock;
static struct proc *current;
static int nextpid = 1;
static struct trapframe shell_tf;

static void setname(char *dst, const char *src) {
  strncpy(dst, src ? src : "?", MAX_NAME - 1);
  dst[MAX_NAME - 1] = 0;
}

void procinit(void) {
  initlock(&ptable_lock, "ptable");
  current = NULL;
  nextpid = 1;
  for (int i = 0; i < NPROC; i++) {
    ptable[i].state = P_UNUSED;
    initlock(&ptable[i].lock, "proc");
  }


  struct proc *initp = &ptable[0];
  initp->pid = nextpid++;
  initp->parent_pid = 0;
  initp->state = P_SLEEPING;
  setname(initp->name, "init");
  strcpy(initp->cwd, "/");

  struct proc *sh = &ptable[1];
  sh->pid = nextpid++;
  sh->parent_pid = initp->pid;
  sh->state = P_RUNNING;
  setname(sh->name, "sh");
  strcpy(sh->cwd, "/");
  sh->tf = &shell_tf;
  memset(&shell_tf, 0, sizeof(shell_tf));
  shell_tf.sp = (uint64)user_stack_top;
  shell_tf.sepc = (uint64)user_main;
  shell_tf.sstatus = 0;
  current = sh;
}

struct proc *myproc(void) {
  return current;
}

int allocproc(const char *name) {
  acquire(&ptable_lock);
  for (int i = 0; i < NPROC; i++) {
    if (ptable[i].state == P_UNUSED) {
      struct proc *p = &ptable[i];
      p->pid = nextpid++;
      p->parent_pid = current ? current->pid : 0;
      p->state = P_USED;
      p->killed = 0;
      p->exit_status = 0;
      setname(p->name, name);
      strcpy(p->cwd, current ? current->cwd : "/");
      p->tf = NULL;
      release(&ptable_lock);
      return p->pid;
    }
  }
  release(&ptable_lock);
  return -1;
}

int forkproc(void) {
  return allocproc("child");
}

int enter_childproc(int child_pid) {
  acquire(&ptable_lock);
  struct proc *parent = current;
  struct proc *child = NULL;
  if (!parent) {
    release(&ptable_lock);
    return -1;
  }

  for (int i = 0; i < NPROC; i++) {
    if (ptable[i].state != P_UNUSED &&
        ptable[i].pid == child_pid &&
        ptable[i].parent_pid == parent->pid) {
      child = &ptable[i];
      break;
    }
  }
  if (!child || child->state != P_USED) {
    release(&ptable_lock);
    return -1;
  }

  parent->state = P_SLEEPING;
  child->state = P_RUNNING;
  child->tf = parent->tf;
  setname(child->name, "sh");
  current = child;
  release(&ptable_lock);
  return 0;
}

int leave_childproc(int parent_pid) {
  acquire(&ptable_lock);
  struct proc *child = current;
  struct proc *parent = NULL;
  if (!child) {
    release(&ptable_lock);
    return -1;
  }

  for (int i = 0; i < NPROC; i++) {
    if (ptable[i].state != P_UNUSED && ptable[i].pid == parent_pid) {
      parent = &ptable[i];
      break;
    }
  }
  if (!parent || child == parent || child->parent_pid != parent->pid ||
      child->state != P_RUNNING) {
    release(&ptable_lock);
    return -1;
  }

  child->state = P_USED;
  parent->state = P_RUNNING;
  current = parent;
  release(&ptable_lock);
  return 0;
}

int execproc(const char *name) {
  if (!current || !name) return -1;
  setname(current->name, name);
  return 0;
}

void exitproc(int status) {
  if (!current) return;
  acquire(&current->lock);
  current->exit_status = status;
  current->state = P_ZOMBIE;
  release(&current->lock);
}

int waitproc(int *status) {
  if (!current) return -1;
  acquire(&ptable_lock);
  for (int i = 0; i < NPROC; i++) {
    if (ptable[i].parent_pid == current->pid && ptable[i].state == P_ZOMBIE) {
      int pid = ptable[i].pid;
      if (status) *status = ptable[i].exit_status;
      ptable[i].state = P_UNUSED;
      release(&ptable_lock);
      return pid;
    }
  }
  release(&ptable_lock);
  return -1;
}

int waitpidproc(int id, int *status) {
  if (!current) return -1;
  acquire(&ptable_lock);
  for (int i = 0; i < NPROC; i++) {
    if (ptable[i].parent_pid == current->pid && ptable[i].state == P_ZOMBIE && ptable[i].pid == id) {
      int pid = ptable[i].pid;
      if (status) *status = ptable[i].exit_status;
      ptable[i].state = P_UNUSED;
      release(&ptable_lock);
      return pid;
    }
  }
  release(&ptable_lock);
  return -1;
}

int killproc(int pid) {
  acquire(&ptable_lock);
  for (int i = 0; i < NPROC; i++) {
    if (ptable[i].state != P_UNUSED && ptable[i].pid == pid) {
      ptable[i].killed = 1;
      if (ptable[i].state == P_SLEEPING) ptable[i].state = P_RUNNABLE;
      else if (&ptable[i] != current &&
               (ptable[i].state == P_USED || ptable[i].state == P_RUNNABLE))
        ptable[i].state = P_ZOMBIE;
      release(&ptable_lock);
      return 0;
    }
  }
  release(&ptable_lock);
  return -1;
}

const char *procstatename(int state) {
  switch (state) {
    case P_UNUSED: return "UNUSED";
    case P_USED: return "USED";
    case P_SLEEPING: return "SLEEPING";
    case P_RUNNABLE: return "RUNNABLE";
    case P_RUNNING: return "RUNNING";
    case P_ZOMBIE: return "ZOMBIE";
  }
  return "?";
}

int proc_snapshot(struct uproc *dst, int max) {
  if (!dst || max <= 0) return -1;
  acquire(&ptable_lock);
  int n = 0;
  for (int i = 0; i < NPROC && n < max; i++) {
    if (ptable[i].state == P_UNUSED) continue;
    dst[n].pid = ptable[i].pid;
    dst[n].state = ptable[i].state;
    dst[n].parent_pid = ptable[i].parent_pid;
    dst[n].exit_status = ptable[i].exit_status;
    setname(dst[n].name, ptable[i].name);
    n++;
  }
  release(&ptable_lock);
  return n;
}


void scheduler(void) {
  for (;;) {
    acquire(&ptable_lock);
    for (int i = 0; i < NPROC; i++) {
      if (ptable[i].state == P_RUNNABLE) {
        ptable[i].state = P_RUNNING;
        current = &ptable[i];
      }
    }
    release(&ptable_lock);
    asm volatile("wfi");
  }
}
