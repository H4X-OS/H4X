


#ifndef H4X_USER_H
#define H4X_USER_H

#include "../kernel/types.h"
#include "../kernel/param.h"
#include "../kernel/syscall.h"
#include "../kernel/proc.h"
#include "../include/stat.h"
#include "../include/fcntl.h"

#define FS_DIR  1
#define FS_FILE 2
#define FS_DEV  3

int fork(void);
void exit(int status);
int wait(int *status);
int kill(int pid);
int exec(const char *name);
int getpid(void);
int getppid(void);
int sleep(int ticks);
int enter_child(int child_pid);
int leave_child(int parent_pid);
int open(const char *path, int mode);
int close(int fd);
int read(int fd, void *buf, int n);
int write(int fd, const void *buf, int n);
int fstat(int fd, struct stat *st);
int mkdir(const char *path);
int chdir(const char *path);
int unlink(const char *path);
int dup(int fd);
int pipe(int fds[2]);
int readdir(int fd, char *name, int name_len, int *type, int *inum);
int ps(struct uproc *rows, int max);
int pwd(char *buf, int max);
int uptime(void);

int ustrlen(const char *s);
int ustrcmp(const char *a, const char *b);
int atoi(const char *s);
void uputs(const char *s);
void uputint(int x);
void uprintf(const char *fmt, ...);

void user_main(void);
void sh_main(void);
int cmd_ls(const char *path);
int cmd_mkdir(const char *path);
int cmd_cat(const char *path);
int cmd_echo(char **argv, int argc);
int cmd_hello(char **argv, int argc);
int cmd_rm(const char *path);
int cmd_ps(void);

#endif
