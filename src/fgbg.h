#ifndef FGBG_H
#define FGBG_H

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

void fg(char *argv[]);
void bg(char *argv[]);

#endif // FGBG_H