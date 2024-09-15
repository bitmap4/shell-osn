#include "jobs.h"

void sigchld_handler(int _) {
    int status;
    pid_t pid;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        for (int i = 0; i < MAX_JOBS; i++) {
            if (jobs[i].pid == pid) {
                if (WIFEXITED(status)) {
                    printf("%s ended normally (%d)\n", jobs[i].cmd, pid);
                    memset(&jobs[i], 0, sizeof(struct job));
                    memset(&jobs[i].pid, 0, sizeof(jobs[i].status));
                } else {
                    printf("%s ended abruptly (%d)\n", jobs[i].cmd, pid);
                    memset(&jobs[i], 0, sizeof(struct job));
                    memset(&jobs[i].pid, 0, sizeof(jobs[i].status));
                }
                break;
            }
        }
    }
}

void sigint_handler(int sig) { siglongjmp(env, 42); }

void sigtstp_handler(int sig) { return; }

int add_job(pid_t pid, char *cmd) {
    int i = 0;
    for (; i < MAX_JOBS; i++) {
        if (jobs[i].pid == 0) {
            jobs[i].pid = pid;
            jobs[i].job_id = i+1;
            strncpy(jobs[i].cmd, cmd, sizeof(jobs[i].cmd) - 1);
            strcpy(jobs[i].status, "running");
            break;
        }
    }
    return i+1;
}