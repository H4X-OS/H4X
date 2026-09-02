


#ifndef H4X_RISCV_H
#define H4X_RISCV_H

#include "types.h"

static inline uint64 r_sstatus(void) { uint64 x; asm volatile("csrr %0, sstatus" : "=r"(x)); return x; }
static inline void w_sstatus(uint64 x) { asm volatile("csrw sstatus, %0" :: "r"(x)); }
static inline uint64 r_sepc(void) { uint64 x; asm volatile("csrr %0, sepc" : "=r"(x)); return x; }
static inline void w_sepc(uint64 x) { asm volatile("csrw sepc, %0" :: "r"(x)); }
static inline uint64 r_scause(void) { uint64 x; asm volatile("csrr %0, scause" : "=r"(x)); return x; }
static inline uint64 r_stval(void) { uint64 x; asm volatile("csrr %0, stval" : "=r"(x)); return x; }
static inline void w_stvec(uint64 x) { asm volatile("csrw stvec, %0" :: "r"(x)); }
static inline uint64 r_stvec(void) { uint64 x; asm volatile("csrr %0, stvec" : "=r"(x)); return x; }
static inline void w_sscratch(uint64 x) { asm volatile("csrw sscratch, %0" :: "r"(x)); }
static inline uint64 r_sie(void) { uint64 x; asm volatile("csrr %0, sie" : "=r"(x)); return x; }
static inline void w_sie(uint64 x) { asm volatile("csrw sie, %0" :: "r"(x)); }
static inline void intr_on(void) { asm volatile("csrsi sstatus, 2"); }
static inline void intr_off(void) { asm volatile("csrci sstatus, 2"); }
static inline void sfence_vma(void) { asm volatile("sfence.vma zero, zero"); }
static inline uint64 r_time(void) { uint64 x; asm volatile("rdtime %0" : "=r"(x)); return x; }

#define SSTATUS_SIE  (1UL << 1)
#define SSTATUS_SPIE (1UL << 5)
#define SSTATUS_SPP  (1UL << 8)

#define SCAUSE_INTERRUPT (1UL << 63)
#define SCAUSE_ECALL_U   8UL
#define SCAUSE_ILLEGAL   2UL

static inline uint64 r_mstatus(void) { uint64 x; asm volatile("csrr %0, mstatus" : "=r"(x)); return x; }
static inline void w_mstatus(uint64 x) { asm volatile("csrw mstatus, %0" :: "r"(x)); }
static inline void w_mepc(uint64 x) { asm volatile("csrw mepc, %0" :: "r"(x)); }
static inline void w_medeleg(uint64 x) { asm volatile("csrw medeleg, %0" :: "r"(x)); }
static inline void w_mideleg(uint64 x) { asm volatile("csrw mideleg, %0" :: "r"(x)); }
static inline void w_pmpaddr0(uint64 x) { asm volatile("csrw pmpaddr0, %0" :: "r"(x)); }
static inline void w_pmpcfg0(uint64 x) { asm volatile("csrw pmpcfg0, %0" :: "r"(x)); }
static inline void w_satp(uint64 x) { asm volatile("csrw satp, %0" :: "r"(x)); }

#endif
