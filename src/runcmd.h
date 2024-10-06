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
#include "jobs.h"
#include "top.h"
#include "ping.h"
#include "fgbg.h"
#include "neonate.h"
#include "iman.h"
#include "exit1.h"
#include <sys/wait.h>
#include <stdlib.h>
#include <time.h>
#include <setjmp.h>
// #include <signal.h>

extern char *prevdir;
extern int foreground_pid;
extern jmp_buf env;

void runcmd(struct cmd *cmd);

#endif // RUNCMD_H