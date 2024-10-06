#include "getcmd.h"

char home[2048];
char prompt[4096];

int getcmd(char *buf, int n) {
    if (!is_main) panic("duplicate shell ended\n");

    struct utsname sysInfo;
    if (uname(&sysInfo) == -1) {
        perror("uname");
    }

    struct passwd *pw = getpwuid(getuid());
    char *username = pw ? pw->pw_name : "unknown";

    char cwd[2048];
    getcwd(cwd, 2048);

    // replace home with ~ in cwd
    if (strstr(cwd, home) == cwd) {
        char *temp = (char *)malloc(2048);
        strcpy(temp, "~");
        strcat(temp, cwd + strlen(home));
        strcpy(cwd, temp);
        free(temp);
    }

    sprintf(prompt, "<\033[01;32m%s@%s\033[00m:\033[01;34m%s\033[00m%s> ", username, sysInfo.nodename, cwd, prevcmd);
    // fprintf(stdout, "%s", prompt);

    memset(buf, 0, n);
    // if (fgets(buf, n, stdin) == 0) return -1;
    char *line = readline(prompt);
    if (line == NULL) return -1;
    if (strlen(line) > 0) add_history(line);
    strncpy(buf, line, n);
    free(line);

    return 0;
}