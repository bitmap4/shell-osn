#ifndef COMMANDS_H
#define COMMANDS_H

#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <fcntl.h>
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

/*
    * `type:int`        REDIR
    * `cmd:struct cmd*` command to run
    * `file:char*`       starting pointer to filename
    * `efile:char*`      ending pointer to filename
    * `mode:int`        mode to open file
    * `fd:int`          file descriptor
*/
struct redircmd {
    int type;
    struct cmd *cmd;
    char* file;
    char* efile;
    int mode;
    int fd;
};


extern char *aliases[1024][2];

struct cmd *parsecmd(char *buf);

#endif // COMMANDS_H