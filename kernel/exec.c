



#include "types.h"
#include "proc.h"
#include "defs.h"

int execve_educational(const char *name) {
  if (!name || !name[0]) return -1;
  return execproc(name);
}
