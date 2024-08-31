#ifndef RUNCMD_H
#define RUNCMD_H

#include "commands.h"
#include "panic.h"
#include "fork1.h"
#include <sys/wait.h>

void runcmd(struct cmd *cmd);

#endif // RUNCMD_H