


#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "syscall.h"

extern void userret(struct trapframe *tf);

void trapinit(void) {
  w_stvec((uint64)uservec);
  intr_on();
}

void enter_user(struct trapframe *tf) {
  w_stvec((uint64)uservec);
  w_sscratch((uint64)tf);
  uint64 s = r_sstatus();
  s &= ~SSTATUS_SPP;
  s |= SSTATUS_SPIE;
  w_sstatus(s);
  w_sepc(tf->sepc);
  asm volatile("sret");
  for (;;) asm volatile("wfi");
}

void usertrapret(struct trapframe *tf) {
  w_stvec((uint64)uservec);
  uint64 s = r_sstatus();
  s &= ~SSTATUS_SPP;
  s |= SSTATUS_SPIE;
  tf->sstatus = s;
  w_sscratch((uint64)tf);
  w_sepc(tf->sepc);
  asm volatile("csrw sstatus, %0" :: "r"(s));
}

void usertrap(struct trapframe *tf) {
  struct proc *p = myproc();
  uint64 cause = r_scause();
  tf->scause = cause;
  tf->sepc = r_sepc();
  if (cause == SCAUSE_ECALL_U) {
    tf->sepc += 4;
    syscall(tf);
  } else if (cause & SCAUSE_INTERRUPT) {

  } else {
    kprintf("\n[usertrap] pid=%d cause=%x stval=%x\n",
            p ? p->pid : -1, cause, r_stval());
    if (p) p->killed = 1;
  }
  if (p && p->killed) exitproc(-1);
  usertrapret(tf);
}
