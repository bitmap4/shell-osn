#ifndef HOP_H
#define HOP_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "tokens.h"
#include "commands.h"

void hop(struct execcmd *ecmd, char *home, char *prevdir[]);

#endif // HOP_H