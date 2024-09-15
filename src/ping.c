#include "ping.h"

void ping(char *argv[]) {
    // ping <pid> <signal_number>
    if (!argv[1] || !argv[2]) {
        fprintf(stderr, "ping: invalid arguments\n");
        return;
    }

    int pid = atoi(argv[1]);
    int sig = atoi(argv[2]);

    if (kill(pid, sig%32) < 0) {
        fprintf(stderr, "ping: ping failed\n");
    } else {
        fprintf(stderr, "Sent signal %d to process with pid %d\n", sig, pid);
    }
}