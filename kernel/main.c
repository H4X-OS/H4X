


#include "types.h"
#include "defs.h"
#include "proc.h"

void kernel_main(void) {
  consoleinit();
  kprintf("\nH4X booting...\n");

  kinit();
  kprintf("[ok] kalloc\n");
  kvminit();
  kprintf("[ok] vm\n");
  procinit();
  kprintf("[ok] proc\n");
  fsinit();
  kprintf("[ok] fs\n");
  bioinit();
  loginit();
  virtio_disk_init();
  timerinit();
  kprintf("[ok] timer\n");
  trapinit();
  kprintf("[ok] trap\n");

  kprintf("[ok] init pid=%d, shell pid=%d\n", 1, myproc()->pid);
  kprintf("[ok] entering user mode; type help\n\n");
  enter_user(myproc()->tf);
  panic("enter_user returned");
}
