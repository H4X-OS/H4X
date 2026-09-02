



#include "types.h"
#include "param.h"
#include "fs.h"
#include "file.h"
#include "proc.h"
#include "defs.h"
#include "fcntl.h"

extern void pipeinit(void);
extern int pipe_create(int fds[2]);
extern int pipe_read(int index, void *dst, int n);
extern int pipe_write(int index, const void *src, int n);

static struct inode inodes[MAX_FILES];
static struct spinlock fs_lock;

static void basename_of(const char *path, char *out) {
  const char *p = path;
  while (*p) p++;
  while (p > path && p[-1] != '/') p--;
  strncpy(out, p, MAX_NAME - 1);
  out[MAX_NAME - 1] = 0;
}

static void normalize(const char *cwd, const char *path, char *out) {
  char tmp[MAX_PATH];
  int pos = 0;
  if (path && path[0] == '/') {
    tmp[pos++] = '/';
  } else {
    strncpy(tmp, cwd && cwd[0] ? cwd : "/", MAX_PATH - 1);
    tmp[MAX_PATH - 1] = 0;
    pos = (int)strlen(tmp);
    if (pos == 0) tmp[pos++] = '/';
    if (tmp[pos - 1] != '/') tmp[pos++] = '/';
  }
  const char *p = path ? path : "";
  while (*p == '/') p++;
  while (*p && pos < MAX_PATH - 1) {
    char comp[MAX_NAME];
    int n = 0;
    while (*p && *p != '/' && n < MAX_NAME - 1) comp[n++] = *p++;
    comp[n] = 0;
    while (*p == '/') p++;
    if (!strcmp(comp, ".") || !comp[0]) continue;
    if (!strcmp(comp, "..")) {
      if (pos > 1 && tmp[pos - 1] == '/') pos--;
      while (pos > 1 && tmp[pos - 1] != '/') pos--;
      continue;
    }
    if (pos > 1 && tmp[pos - 1] != '/') tmp[pos++] = '/';
    for (int i = 0; i < n && pos < MAX_PATH - 1; i++) tmp[pos++] = comp[i];
    tmp[pos++] = '/';
  }
  if (pos > 1 && tmp[pos - 1] == '/') pos--;
  tmp[pos] = 0;
  strncpy(out, tmp, MAX_PATH - 1);
  out[MAX_PATH - 1] = 0;
}

static int find_path(const char *path) {
  for (int i = 0; i < MAX_FILES; i++)
    if (inodes[i].used && !strcmp(inodes[i].path, path)) return i;
  return -1;
}

static int free_inode(void) {
  for (int i = 1; i < MAX_FILES; i++) if (!inodes[i].used) return i;
  return -1;
}

static int parent_path(const char *path, char *parent) {
  strncpy(parent, path, MAX_PATH - 1);
  parent[MAX_PATH - 1] = 0;
  int n = (int)strlen(parent);
  while (n > 1 && parent[n - 1] != '/') n--;
  if (n <= 1) { strcpy(parent, "/"); return 0; }
  parent[n - 1] = 0;
  return 0;
}

void fsinit(void) {
  initlock(&fs_lock, "fs");
  memset(inodes, 0, sizeof(inodes));
  inodes[0].used = 1;
  inodes[0].inum = 1;
  inodes[0].type = FS_DIR;
  inodes[0].parent = 0;
  inodes[0].nlink = 1;
  strcpy(inodes[0].name, "/");
  strcpy(inodes[0].path, "/");
  initsleeplock(&inodes[0].lock, "root");
  fileinit();
  pipeinit();
  fs_seed();
}

void fs_seed(void) {
  int fd = fs_open("/", "/README", O_CREATE | O_RDWR);
  if (fd >= 0) {
    const char *msg = "H4X educational operating system\nType 'help' in the shell.\n";
    fs_write(fd, msg, (int)strlen(msg));
    fs_close(fd);
  }
  int welcome = fs_open("/", "/welcome", O_CREATE | O_RDWR);
  if (welcome >= 0) {
    const char *msg = "Welcome to H4X!\n";
    fs_write(welcome, msg, (int)strlen(msg));
    fs_close(welcome);
  }
  fs_mkdir("/", "/tmp");
}

int fs_open(const char *cwd, const char *path, int mode) {
  char abs[MAX_PATH];
  normalize(cwd, path, abs);
  acquire(&fs_lock);
  int idx = find_path(abs);
  if (idx < 0 && (mode & O_CREATE)) {
    char parent[MAX_PATH];
    parent_path(abs, parent);
    int pidx = find_path(parent);
    if (pidx < 0 || inodes[pidx].type != FS_DIR) {
      release(&fs_lock);
      return -1;
    }
    idx = free_inode();
    if (idx < 0) {
      release(&fs_lock);
      return -1;
    }
    memset(&inodes[idx], 0, sizeof(inodes[idx]));
    inodes[idx].used = 1;
    inodes[idx].inum = idx + 1;
    inodes[idx].type = FS_FILE;
    inodes[idx].parent = pidx;
    inodes[idx].nlink = 1;
    strncpy(inodes[idx].path, abs, MAX_PATH - 1);
    basename_of(abs, inodes[idx].name);
    initsleeplock(&inodes[idx].lock, inodes[idx].name);
  }
  if (idx < 0) {
    release(&fs_lock);
    return -1;
  }
  if ((mode & O_TRUNC) && inodes[idx].type == FS_FILE) inodes[idx].size = 0;
  int fd = file_alloc(idx, mode);
  release(&fs_lock);
  return fd;
}

int fs_read(int fd, void *dst, int n) {
  if (fd == 0) return consoleread(dst, n);
  struct filedesc *f = file_get(fd);
  if (!f || !dst || n < 0) return -1;
  if (f->kind == FD_PIPE) return pipe_read(f->inode_index, dst, n);
  if (f->kind != FD_INODE) return -1;
  struct inode *ip = &inodes[f->inode_index];
  if (ip->type == FS_DIR) return -1;
  acquiresleep(&ip->lock);
  int remain = ip->size - f->offset;
  if (remain < 0) remain = 0;
  if (n > remain) n = remain;
  memcpy(dst, ip->data + f->offset, n);
  f->offset += n;
  releasesleep(&ip->lock);
  return n;
}

int fs_write(int fd, const void *src, int n) {
  if (fd == 1 || fd == 2) return consolewrite(src, n);
  struct filedesc *f = file_get(fd);
  if (!f || !src || n < 0) return -1;
  if (f->kind == FD_PIPE) return pipe_write(f->inode_index, src, n);
  if (f->kind != FD_INODE) return -1;
  struct inode *ip = &inodes[f->inode_index];
  if (ip->type != FS_FILE ||
      (((f->flags & O_RDONLY) == O_RDONLY) &&
       (f->flags & O_WRONLY) == 0 && (f->flags & O_RDWR) == 0)) {

    if (!(f->flags & O_WRONLY) && !(f->flags & O_RDWR)) return -1;
  }
  acquiresleep(&ip->lock);
  if (f->offset + n > MAX_FILEDATA) n = MAX_FILEDATA - f->offset;
  if (n < 0) n = 0;
  memcpy(ip->data + f->offset, src, n);
  f->offset += n;
  if (f->offset > ip->size) ip->size = f->offset;
  releasesleep(&ip->lock);
  return n;
}

int fs_close(int fd) { return file_close(fd); }

int fs_fstat(int fd, struct stat *st) {
  struct filedesc *f = file_get(fd);
  if (!f || !st) return -1;
  if (f->kind == FD_CONSOLE || f->kind == FD_PIPE) {
    st->dev = 1; st->inum = 0; st->type = FS_DEV; st->nlink = 1; st->size = 0;
    return 0;
  }
  struct inode *ip = &inodes[f->inode_index];
  st->dev = 1; st->inum = ip->inum; st->type = ip->type; st->nlink = ip->nlink; st->size = ip->size;
  return 0;
}

int fs_mkdir(const char *cwd, const char *path) {
  char abs[MAX_PATH], parent[MAX_PATH];
  normalize(cwd, path, abs);
  parent_path(abs, parent);
  acquire(&fs_lock);
  if (find_path(abs) >= 0) { release(&fs_lock); return -1; }
  int pidx = find_path(parent), idx = free_inode();
  if (pidx < 0 || idx < 0 || inodes[pidx].type != FS_DIR) { release(&fs_lock); return -1; }
  memset(&inodes[idx], 0, sizeof(inodes[idx]));
  inodes[idx].used = 1; inodes[idx].inum = idx + 1; inodes[idx].type = FS_DIR;
  inodes[idx].parent = pidx; inodes[idx].nlink = 1;
  strncpy(inodes[idx].path, abs, MAX_PATH - 1); basename_of(abs, inodes[idx].name);
  initsleeplock(&inodes[idx].lock, inodes[idx].name);
  release(&fs_lock);
  return 0;
}

int fs_chdir(char *cwd, const char *path) {
  if (!cwd || !path) return -1;
  char abs[MAX_PATH];
  normalize(cwd, path, abs);
  acquire(&fs_lock);
  int idx = find_path(abs);
  int ok = idx >= 0 && inodes[idx].type == FS_DIR;
  if (ok) strcpy(cwd, abs);
  release(&fs_lock);
  return ok ? 0 : -1;
}

int fs_unlink(const char *cwd, const char *path) {
  char abs[MAX_PATH];
  normalize(cwd, path, abs);
  if (!strcmp(abs, "/")) return -1;
  acquire(&fs_lock);
  int idx = find_path(abs);
  if (idx < 0) { release(&fs_lock); return -1; }
  for (int i = 0; i < MAX_FILES; i++) {
    if (inodes[i].used && inodes[i].parent == idx) { release(&fs_lock); return -1; }
  }
  inodes[idx].used = 0;
  release(&fs_lock);
  return 0;
}

int fs_readdir(int fd, char *name, int name_len, int *type, int *inum) {
  struct filedesc *f = file_get(fd);
  if (!f || f->kind != FD_INODE || !name || name_len <= 0) return -1;
  struct inode *dir = &inodes[f->inode_index];
  if (dir->type != FS_DIR) return -1;
  for (int i = f->offset; i < MAX_FILES; i++) {
    f->offset = i + 1;
    if (i != f->inode_index && inodes[i].used && inodes[i].parent == f->inode_index) {
      strncpy(name, inodes[i].name, name_len - 1); name[name_len - 1] = 0;
      if (type) *type = inodes[i].type;
      if (inum) *inum = inodes[i].inum;
      return 1;
    }
  }
  return 0;
}

int fs_dup(int fd) { return file_dup(fd); }
int fs_pipe(int fds[2]) { return pipe_create(fds); }
