


#ifndef H4X_DEFS_H
#define H4X_DEFS_H

#include "types.h"
#include "trap.h"
#include "proc.h"
#include "fs.h"
#include "file.h"

void kinit(void);
void *kalloc(void);
void kfree(void *p);
void kvminit(void);
int copyin(void *dst, uint64 src, int len);
int copyout(uint64 dst, const void *src, int len);
int copyinstr(char *dst, uint64 src, int max);

void uartinit(void);
void uartputc(int c);
int uartgetc(void);
void consoleinit(void);
int consoleread(void *dst, int n);
int consolewrite(const void *src, int n);
void kprintf(const char *fmt, ...);
void panic(const char *msg);

void timerinit(void);
uint64 ticks_now(void);
void sleep_ticks(int n);
void qemu_shutdown(void);

void bioinit(void);
void loginit(void);
void virtio_disk_init(void);
void trapinit(void);

int sys_argint(struct trapframe *tf, int n, int *out);
int sys_argaddr(struct trapframe *tf, int n, uint64 *out);
int sys_argstr(struct trapframe *tf, int n, char *buf, int max);

void *memset(void *dst, int c, size_t n);
void *memcpy(void *dst, const void *src, size_t n);
void *memmove(void *dst, const void *src, size_t n);
int memcmp(const void *a, const void *b, size_t n);
size_t strlen(const char *s);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t n);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, size_t n);

#endif
