#include "hop.h"

void hop(char *argv[]) {
    if (!is_main) panic("hop failed: tried to hop in forked process");

    char *tempdir = getcwd(NULL, 0);
    if (argv[1] == NULL) {         // handle no arguments
        if (chdir(home) < 0) fprintf(stderr, "cannot hop to %s\n", home);
        else fprintf(stdout, "%s\n", home);
        strcpy(prevdir, tempdir);
        free(tempdir);
        return;
    }
    // char *temp = ps;                    // handle multiple arguments
    // while (*temp != 0) {
    //     if (*temp == ' ')  *temp = '/';
    //     if (*temp == '\\') sprintf(temp, "%s", temp+1);
    //     temp++;
    // }
    int i=1;
    while (argv[i]) {
        if (argv[i][0] == '-') argv[i] = prevdir;    // handle -
        if (argv[i][0] == '~') {                 // handle ~
            char temp[4096];
            sprintf(temp, "%s%s", home, argv[i]+1);
            strcpy(argv[i], temp);
        }
        if (chdir(argv[i]) < 0) {                // hop
            fprintf(stderr, "cannot hop to %s\n", argv[i]);
            // free(tempdir);
            // exit(1);
        }
        i++;
    }
    
    char* cwd = getcwd(NULL, 0);
    fprintf(stdout, "%s\n", cwd);
    free(cwd);
    strcpy(prevdir, tempdir);
    free(tempdir);

    return;
}