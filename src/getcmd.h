#ifndef GETCMD_H
#define GETCMD_H

#include "fork1.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/utsname.h>
#include <pwd.h>
#include <readline/readline.h>
#include <readline/history.h>

extern char home[2048];
extern char prompt[4096];
extern char prevcmd[512];
extern int is_main;

int getcmd(char *buf, int n);

#endif // GETCMD_H