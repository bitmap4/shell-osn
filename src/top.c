#include "top.h"

int job_name_cmp(const void *a, const void *b) {
    struct job *job_a = (struct job *)a;
    struct job *job_b = (struct job *)b;
    if (!job_a->pid) return 1;
    if (!job_b->pid) return -1;
    return strcmp(((struct job *)a)->cmd, ((struct job *)b)->cmd);
}

void activities() {
    // print about all jobs
    struct job jobs_cpy[MAX_JOBS];
    memset(jobs_cpy, 0, sizeof(jobs_cpy));
    // copy jobs to jobs_cpy

    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid != 0) {
            jobs_cpy[i].pid = jobs[i].pid;
            jobs_cpy[i].job_id = jobs[i].job_id;
            strcpy(jobs_cpy[i].status, jobs[i].status);
            strcpy(jobs_cpy[i].cmd, jobs[i].cmd);
        }
    }

    // sort jobs_cpy by job name
    qsort(jobs_cpy, MAX_JOBS, sizeof(struct job), job_name_cmp);

    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs_cpy[i].pid != 0) {
            char state[16], path[4096];

            sprintf(path, "/proc/%d/stat", jobs_cpy[i].pid);
            FILE *file = fopen(path, "r");
            if (file) fscanf(file, "%*d %*s %c", jobs_cpy[i].status);
            else perror("Error reading process status");

            switch (jobs_cpy[i].status[0]) {
                case 'R': strcpy(state, "Running"); break;
                case 'S': strcpy(state, "Sleeping"); break;
                case 'D': strcpy(state, "Waiting"); break;
                case 'Z': strcpy(state, "Zombie"); break;
                case 'T': strcpy(state, "Stopped"); break;
                default: strcpy(state, "Unknown");
            }

            printf("%d : %s - %s\n", jobs_cpy[i].pid, state, jobs_cpy[i].cmd);
        }
    }
}