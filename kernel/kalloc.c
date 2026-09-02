


#include "types.h"
#include "param.h"
#include "spinlock.h"
#include "defs.h"

static uint8 pages[KHEAP_PAGES][PAGE_SIZE] __attribute__((aligned(PAGE_SIZE)));
static uint8 used[KHEAP_PAGES];
static struct spinlock kmem_lock;

void kinit(void) {
  initlock(&kmem_lock, "kmem");
  for (int i = 0; i < KHEAP_PAGES; i++) used[i] = 0;
}

void *kalloc(void) {
  acquire(&kmem_lock);
  for (int i = 0; i < KHEAP_PAGES; i++) {
    if (!used[i]) {
      used[i] = 1;
      release(&kmem_lock);
      memset(pages[i], 0, PAGE_SIZE);
      return pages[i];
    }
  }
  release(&kmem_lock);
  return NULL;
}

void kfree(void *p) {
  if (!p) return;
  uintptr base = (uintptr)pages;
  uintptr addr = (uintptr)p;
  if (addr < base || addr >= base + KHEAP_PAGES * PAGE_SIZE) return;
  int idx = (int)((addr - base) / PAGE_SIZE);
  acquire(&kmem_lock);
  used[idx] = 0;
  release(&kmem_lock);
}
