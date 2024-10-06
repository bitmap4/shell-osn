#include "exit1.h"

void exit1(char *argv[]) {
    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid) {
            kill(jobs[i].pid, SIGKILL);
            memset(&jobs[i], 0, sizeof(struct job));
        }
    }
    if (argv[1]) exit(atoi(argv[1]));
    else exit(0);
}