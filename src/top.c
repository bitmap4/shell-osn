#include "top.h"

void activities() {
    // print about all jobs
    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid != 0) {
            char state[16], path[4096];

            sprintf(path, "/proc/%d/stat", jobs[i].pid);
            FILE *file = fopen(path, "r");
            if (file) fscanf(file, "%*d %*s %c", jobs[i].status);
            else perror("Error reading process status");

            switch (jobs[i].status[0]) {
                case 'R': strcpy(state, "Running"); break;
                case 'S': strcpy(state, "Sleeping"); break;
                case 'D': strcpy(state, "Waiting"); break;
                case 'Z': strcpy(state, "Zombie"); break;
                case 'T': strcpy(state, "Stopped"); break;
                default: strcpy(state, "Unknown");
            }

            printf("%d : %s - %s\n", jobs[i].pid, state, jobs[i].cmd);
        }
    }
}