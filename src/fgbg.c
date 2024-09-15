#include "fgbg.h"

void fg(char *argv[]) {
    pid_t pid = atoi(argv[1]); // Convert the first argument to a PID
    if (pid <= 0) {
        fprintf(stderr, "Invalid PID\n");
        return;
    }

    // Give control of the terminal to the process group of the specified PID
    if (tcsetpgrp(STDIN_FILENO, pid) == -1) {
        perror("tcsetpgrp");
        return;
    }

    // Send SIGCONT to resume the process if it's suspended
    if (kill(pid, SIGCONT) == -1) {
        perror("kill");
        return;
    }

    // Wait for the process to complete
    int status;
    if (waitpid(pid, &status, WUNTRACED) == -1) {
        perror("waitpid");
    }

    // After the process finishes, return control to the shell process group
    if (tcsetpgrp(STDIN_FILENO, getpgrp()) == -1) {
        perror("tcsetpgrp");
    }
}

void bg(char *argv[]) {
    pid_t pid = atoi(argv[1]); // Convert the first argument to a PID
    if (pid <= 0) {
        fprintf(stderr, "Invalid PID\n");
        return;
    }

    // Send SIGCONT to resume the process in the background
    if (kill(pid, SIGCONT) == -1) {
        perror("kill");
    }
}