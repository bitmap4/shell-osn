#ifndef RUNCMD_H
#define RUNCMD_H

#include "commands.h"
#include "panic.h"
#include "fork1.h"
#include "getcmd.h"
#include "hop.h"
#include "log.h"
#include "reveal.h"
#include "proclore.h"
#include "seek.h"
#include <sys/wait.h>
#include <stdlib.h>
#include <time.h>
// #include <signal.h>

extern char *prevdir;

void sigchld_handler(int sig);
void runcmd(struct cmd *cmd, int is_main);

#endif // RUNCMD_H