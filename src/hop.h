#ifndef HOP_H
#define HOP_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "tokens.h"
#include "commands.h"
#include "fork1.h"
#include "getcmd.h"
#include "runcmd.h"

void hop(char *argv[]);

#endif // HOP_H