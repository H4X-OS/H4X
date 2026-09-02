


#ifndef H4X_FILE_H
#define H4X_FILE_H

#include "types.h"

struct filedesc {
  int used;
  int kind;
  int ref;
  int inode_index;
  int offset;
  int flags;
};

#define FD_CONSOLE 1
#define FD_INODE   2
#define FD_PIPE    3

void fileinit(void);
int file_alloc(int inode_index, int flags);
int file_alloc_pipe(int pipe_index, int flags);
int file_close(int fd);
int file_dup(int fd);
struct filedesc *file_get(int fd);

#endif
