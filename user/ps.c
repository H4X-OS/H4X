


#include "user.h"

static const char *state_name(int s) {
  switch (s) {
    case P_UNUSED: return "UNUSED";
    case P_USED: return "USED";
    case P_SLEEPING: return "SLEEPING";
    case P_RUNNABLE: return "RUNNABLE";
    case P_RUNNING: return "RUNNING";
    case P_ZOMBIE: return "ZOMBIE";
  }
  return "?";
}

int cmd_ps(void) {
  struct uproc rows[NPROC];
  int n = ps(rows, NPROC);
  if (n < 0) { uputs("ps: syscall failed\n"); return -1; }
  uputs("PID  STATE      NAME       PPID\n");
  for (int i = 0; i < n; i++)
    uprintf("%d    %s  %s  %d\n", rows[i].pid, state_name(rows[i].state),
            rows[i].name, rows[i].parent_pid);
  return 0;
}
