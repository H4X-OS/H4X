


#include "types.h"
#include "riscv.h"
#include "memlayout.h"
#include "defs.h"

static uint64 boot_time;

void timerinit(void) {
  boot_time = *(volatile uint64 *)CLINT_MTIME;
}

uint64 ticks_now(void) {

  return (*(volatile uint64 *)CLINT_MTIME - boot_time) / 1000000UL;
}

void qemu_shutdown(void) {





  *(volatile uint32 *)(QEMU_TEST) = 0x5555;
  for (;;) asm volatile("wfi");
}

void sleep_ticks(int n) {
  if (n <= 0) return;
  struct proc *p = myproc();
  if (p && p->state == P_RUNNING) p->state = P_SLEEPING;
  uint64 start = ticks_now();
  while (ticks_now() - start < (uint64)n) asm volatile("nop");
  if (p && p->state == P_SLEEPING) p->state = P_RUNNING;
}
