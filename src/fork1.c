#include "fork1.h"

int fork1() {
    int pid = fork();
    if (pid < 0) {
        panic("fork");
    }
    return pid;
}