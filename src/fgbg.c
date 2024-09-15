#include "fgbg.h"

void fg(char *argv[]) {
    pid_t pid = atoi(argv[1]);
    if (pid <= 0) {
        fprintf(stderr, "Invalid PID\n");
        return;
    }

    if (tcsetpgrp(STDIN_FILENO, pid) == -1) {
        perror("tcsetpgrp");
        return;
    }

    if (kill(pid, SIGCONT) == -1) {
        perror("kill");
        return;
    }

    int status;
    if (waitpid(pid, &status, WUNTRACED) == -1) perror("waitpid");

    if (tcsetpgrp(STDIN_FILENO, getpgrp()) == -1) perror("tcsetpgrp");
}

void bg(char *argv[]) {
    pid_t pid = atoi(argv[1]);
    if (pid <= 0) {
        fprintf(stderr, "Invalid PID\n");
        return;
    }
    
    if (kill(pid, SIGCONT) == -1) {
        perror("kill");
    }
}