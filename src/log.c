#include "log.h"

#define MAX_COMMANDS 15
#define MAX_COMMAND_LENGTH 4096

char LOG_FILE[] = "/yotsh.log";
char LOG_FILE_PATH[2048] = "";

int write_log(char *buf) {
    int fd = open(LOG_FILE_PATH, O_RDWR | O_CREAT, 0644);
    if (fd == -1) {
        fprintf(stderr, "Error opening log file\n");
        return -1;
    }
    close(fd);

    FILE *f = fopen(LOG_FILE_PATH, "r");
    if (f == NULL) {
        fprintf(stderr, "Error opening log file\n");
        return -2;
    }
    char commands[MAX_COMMANDS][MAX_COMMAND_LENGTH];
    int i;
    for (i = 0; i < MAX_COMMANDS; i++) {
        if (fgets(commands[i], MAX_COMMAND_LENGTH, f) == NULL) break;
        commands[i][strlen(commands[i]) - 1] = 0;
    }
    fclose(f);

    if (strstr(buf, "log")) return i;
    if (i > 0 && strcmp(commands[i - 1], buf) == 0) return i;
    if (buf[0] == 0 || strchr(whitespaces, buf[0])) return i;

    if (i == MAX_COMMANDS) {
        for (int j = 1; j < MAX_COMMANDS; j++) strcpy(commands[j - 1], commands[j]);
        i--;
    }

    strcpy(commands[i], buf);

    f = fopen(LOG_FILE_PATH, "w");
    if (f == NULL) {
        fprintf(stderr, "Error opening log file\n");
        return -3;
    }
    for (int j = 0; j <= i; j++) {
        fprintf(f, "%s\n", commands[j]);
    }

    fclose(f);
    return i + 1;
}

void logcmd(char **argv) {
    // if no arguments, print log
    if (argv[1] == NULL) {
        FILE *f = fopen(LOG_FILE_PATH, "r");
        if (f == NULL) {
            fprintf(stderr, "Error opening log file\n");
            return;
        }
        char buf[MAX_COMMAND_LENGTH];
        while (fgets(buf, MAX_COMMAND_LENGTH, f) != NULL) {
            printf("%s", buf);
        }
        fclose(f);
        return;
    }

    // if argument is execute <i>, execute command i
    if (strcmp(argv[1], "execute") == 0) {
        if (argv[2] == NULL) {
            fprintf(stderr, "Usage: log execute <i>\n");
            return;
        }
        int i = atoi(argv[2]);
        FILE *f = fopen(LOG_FILE_PATH, "r");
        if (f == NULL) {
            fprintf(stderr, "Error opening log file\n");
            return;
        }
        char buf[MAX_COMMAND_LENGTH];
        int total = write_log(""), j = 0;
        while (fgets(buf, MAX_COMMAND_LENGTH, f) != NULL) {
            if (total - j == i) {
                fclose(f);
                runcmd(parsecmd(buf), 1);
                return;
            }
            j++;
        }
        fclose(f);
        fprintf(stderr, "Invalid command number\n");
        return;
    }

    // if argument is purge, delete log file
    if (strcmp(argv[1], "purge") == 0) {
        remove(LOG_FILE_PATH);
        return;
    }
}