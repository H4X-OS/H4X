


#ifndef H4X_SPINLOCK_H
#define H4X_SPINLOCK_H

#include "types.h"

struct spinlock {
  volatile uint32 locked;
  const char *name;
  uint64 owner;
};

void initlock(struct spinlock *lk, const char *name);
void acquire(struct spinlock *lk);
void release(struct spinlock *lk);
int holding(struct spinlock *lk);

#endif
