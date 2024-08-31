#include "hop.h"

void hop(char *ps, char *es, char *home) {
    peek(&ps, es, "");
    if (ps == es) {         // handle no arguments
        if (chdir(home) < 0) fprintf(stderr, "cannot hop to %s\n", home);
        else fprintf(stdout, "%s\n", home);
        return;
    }
    char *temp = ps;        // handle multiple arguments
    while (*temp != 0) {
        if (*temp == ' ') *temp = 0;
        temp++;
    }
    if (ps[0] == '~') {     // handle ~
        char temp[4096];
        sprintf(temp, "%s%s", home, ps+1);
        strcpy(ps, temp);
    }
    if (chdir(ps) < 0) {    // hop
        fprintf(stderr, "cannot hop to %s\n", ps);
    } else {
        char* cwd = getcwd(NULL, 0);
        fprintf(stdout, "%s\n", cwd);
        free(cwd);
    }
    return;
}