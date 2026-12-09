
#include "user.h"

int main(void) {
    int pid = getpid();
    int ppid = getppid();

    uprintf("Current Process PID: %d\n", pid);
    uprintf("Parent Process PID:  %d\n", ppid);

    exit(0);
}
