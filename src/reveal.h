#ifndef REVEAL_H
#define REVEAL_H

#include "commands.h"
#include "runcmd.h"
#include <dirent.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

#define GREEN "\033[0;32m"
#define WHITE "\033[0;37m"
#define BLUE "\033[0;34m"
#define RESET "\033[0m"

void reveal(char **argv);

#endif // REVEAL_H