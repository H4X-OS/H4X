


#ifndef H4X_FS_H
#define H4X_FS_H

#include "types.h"
#include "param.h"
#include "sleeplock.h"

#define FS_DIR  1
#define FS_FILE 2
#define FS_DEV  3

struct inode {
  int used;
  int inum;
  int type;
  int parent;
  int nlink;
  int size;
  char name[MAX_NAME];
  char path[MAX_PATH];
  char data[MAX_FILEDATA];
  struct sleeplock lock;
};

struct stat {
  int dev;
  int inum;
  int type;
  int nlink;
  int size;
};

void fsinit(void);
int fs_open(const char *cwd, const char *path, int mode);
int fs_read(int fd, void *dst, int n);
int fs_write(int fd, const void *src, int n);
int fs_close(int fd);
int fs_fstat(int fd, struct stat *st);
int fs_mkdir(const char *cwd, const char *path);
int fs_chdir(char *cwd, const char *path);
int fs_unlink(const char *cwd, const char *path);
int fs_readdir(int fd, char *name, int name_len, int *type, int *inum);
int fs_dup(int fd);
int fs_pipe(int fds[2]);
void fs_seed(void);

#endif
