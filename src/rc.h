#ifndef SHELL_RC_H
#define SHELL_RC_H

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include "panic.h"
#include "getcmd.h"
#include "tokens.h"

void read_rc(char *aliases[1024][2]);
void delete_aliases(char *aliases[1024][2]);

#endif // SHELL_RC_H