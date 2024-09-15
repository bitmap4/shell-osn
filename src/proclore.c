#include "proclore.h"

void proclorecmd(pid_t pid) {
    char path[4096], status;
    char buffer[256];
    FILE *file;

    // 1. Print PID
    printf("PID: %d\n", pid);

    // 2. Get Process Status (R/R+/S/S+/Z)
    sprintf(path, "/proc/%d/stat", pid);
    file = fopen(path, "r");
    if (file) {
        fscanf(file, "%*d %*s %c", &status);
        printf("Process Status: %c\n", status);
        fclose(file);
    } else {
        perror("Error reading process status");
    }

    // 3. Get Process Group ID
    pid_t pgid = getpgid(pid);
    if (pgid != -1) {
        printf("Process Group ID: %d\n", pgid);
    } else {
        perror("Error getting process group ID");
    }

    // 4. Get Virtual Memory Size (from /proc/[pid]/stat)
    unsigned long vsize;
    file = fopen(path, "r");
    if (file) {
        fscanf(file, "%*d %*s %*c %*d %*d %*d %*d %*d %*u %*u %*u %*u %*u %*u %*d %*d %*d %*d %*d %*d %*u %*u %lu", &vsize);
        printf("Virtual Memory Size: %lu bytes\n", vsize);
        fclose(file);
    } else {
        perror("Error reading virtual memory size");
    }

    // 5. Get Executable Path
    snprintf(path, sizeof(path), "/proc/%d/exe", pid);
    ssize_t len = readlink(path, buffer, sizeof(buffer) - 1);
    if (len != -1) {
        buffer[len] = '\0';
        if (strstr(buffer, home) == buffer) {
            char *temp = (char *)malloc(2048);
            strcpy(temp, "~");
            strcat(temp, buffer + strlen(home));
            strcpy(buffer, temp);
            free(temp);
        }
        printf("Executable Path: %s\n", buffer);
    } else {
        perror("Error reading executable path");
    }
}

void proclore(char *argv[]) {
    int argc = 1;
    while (argv[argc]) {
        argc++;
        break;
    }
    pid_t pid;

    if (argc > 1) pid = (pid_t)atoi(argv[1]);
    else pid = getpid();

    proclorecmd(pid);
    return;
}