


#ifndef H4X_SLEEPLOCK_H
#define H4X_SLEEPLOCK_H

#include "spinlock.h"

struct sleeplock {
  struct spinlock lk;
  int locked;
  const char *name;
};

void initsleeplock(struct sleeplock *lk, const char *name);
void acquiresleep(struct sleeplock *lk);
void releasesleep(struct sleeplock *lk);
int holdingsleep(struct sleeplock *lk);

#endif
