


#include "types.h"
#include "spinlock.h"
#include "riscv.h"

static uint32 xchg(volatile uint32 *addr, uint32 newval) {
  uint32 old;
  asm volatile("amoswap.w.aq %0, %2, (%1)"
               : "=r"(old) : "r"(addr), "r"(newval) : "memory");
  return old;
}

void initlock(struct spinlock *lk, const char *name) {
  lk->locked = 0;
  lk->name = name;
  lk->owner = 0;
}

void acquire(struct spinlock *lk) {
  intr_off();
  while (xchg(&lk->locked, 1) != 0) {}
  lk->owner = 1;
  asm volatile("fence rw, rw" ::: "memory");
}

void release(struct spinlock *lk) {
  asm volatile("fence rw, rw" ::: "memory");
  lk->owner = 0;
  xchg(&lk->locked, 0);
  intr_on();
}

int holding(struct spinlock *lk) {
  return lk->locked && lk->owner;
}
