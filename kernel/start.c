


#include "types.h"
#include "riscv.h"

extern void kernel_main(void);

void start(void) {
  uint64 mstatus = r_mstatus();
  mstatus &= ~(3UL << 11);
  mstatus |= (1UL << 11);
  w_mstatus(mstatus);


  w_medeleg((1UL << 8) | (1UL << 12) | (1UL << 13) | (1UL << 15));
  w_mideleg((1UL << 1) | (1UL << 5) | (1UL << 9));


  w_pmpaddr0(~0UL);
  w_pmpcfg0(0x0FUL);
  w_satp(0);
  sfence_vma();
  w_mepc((uint64)kernel_main);
  asm volatile("mret");
  for (;;) asm volatile("wfi");
}
