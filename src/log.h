#ifndef LOG_H
#define LOG_H

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include "tokens.h"
#include "runcmd.h"

int write_log(char *buf);
void logcmd(char **argv);
extern char LOG_FILE[];
extern char LOG_FILE_PATH[2048];

#endif // LOG_H