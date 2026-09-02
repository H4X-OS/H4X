


#include "types.h"
#include "sleeplock.h"
#include "defs.h"

void initsleeplock(struct sleeplock *lk, const char *name) {
  initlock(&lk->lk, name);
  lk->locked = 0;
  lk->name = name;
}

void acquiresleep(struct sleeplock *lk) {
  for (;;) {
    acquire(&lk->lk);
    if (!lk->locked) {
      lk->locked = 1;
      release(&lk->lk);
      return;
    }
    release(&lk->lk);
  }
}

void releasesleep(struct sleeplock *lk) {
  acquire(&lk->lk);
  lk->locked = 0;
  release(&lk->lk);
}

int holdingsleep(struct sleeplock *lk) {
  int result;
  acquire(&lk->lk);
  result = lk->locked;
  release(&lk->lk);
  return result;
}
