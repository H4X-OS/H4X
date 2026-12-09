


#ifndef H4X_SYSCALL_H
#define H4X_SYSCALL_H

#define SYS_fork      1
#define SYS_exit      2
#define SYS_wait      3
#define SYS_kill      4
#define SYS_exec      5
#define SYS_getpid    6
#define SYS_sleep     7
#define SYS_open      8
#define SYS_close     9
#define SYS_read      10
#define SYS_write     11
#define SYS_fstat     12
#define SYS_mkdir     13
#define SYS_chdir     14
#define SYS_unlink    15
#define SYS_dup       16
#define SYS_pipe      17
#define SYS_readdir   18
#define SYS_ps        19
#define SYS_pwd       20
#define SYS_uptime    21
#define SYS_enter_child 22
#define SYS_leave_child 23
#define SYS_getppid 24
#define SYS_waitpid 25
#define NSYSCALL      26

struct trapframe;
void syscall(struct trapframe *tf);

#endif
