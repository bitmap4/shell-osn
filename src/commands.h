#ifndef COMMANDS_H
#define COMMANDS_H

#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "panic.h"
#include "tokens.h"

#define EXEC 1
#define REDIR 2
#define PIPE 3
#define LIST 4
#define BACK 5

struct cmd {
    int type;
};

struct pipecmd {
    int type;
    struct cmd *left;
    struct cmd *right;
};

struct listcmd {
    int type;
    struct cmd *left;
    struct cmd *right;
};

struct backcmd {
    int type;
    struct cmd *left;
    struct cmd *right;
};

struct execcmd {
    int type;
    char *argv[4096];
    char *eargv[4096];
};

struct redircmd {
    int type;
    struct cmd *cmd;
    char file[4096];
    char efile[4096];
    int mode;
    int fd;
};

struct cmd *parsecmd(char *buf);

#endif // COMMANDS_H