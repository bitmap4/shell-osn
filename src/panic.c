#include "panic.h"

void panic(const char *s) {
    fprintf(stderr, "%s\n", s);
    exit(1);
}