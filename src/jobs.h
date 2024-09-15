#ifndef JOBS_H
#define JOBS_H

#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <signal.h>
#include "commands.h"
#include "runcmd.h"

#define MAX_JOBS 100

struct job {
    pid_t pid;
    int job_id;
    char status[20];
    char cmd[128];
};
extern struct job jobs[MAX_JOBS];

void sigchld_handler(int sig);
void sigtstp_handler(int sig);
void sigint_handler(int sig);
int add_job(pid_t pid, char *cmd);

#endif // JOBS_H