#include "hop.h"

void hop(struct execcmd *ecmd, char *home, char *prevdir[]) {
    char *tempdir = getcwd(NULL, 0);
    if (ecmd->argv[1] == NULL) {         // handle no arguments
        if (chdir(home) < 0) fprintf(stderr, "cannot hop to %s\n", home);
        else fprintf(stdout, "%s\n", home);
        strcpy(*prevdir, tempdir);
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
    while (ecmd->argv[i]) {
        if (ecmd->argv[i][0] == '-') ecmd->argv[i] = *prevdir;    // handle -
        if (ecmd->argv[i][0] == '~') {                 // handle ~
            char temp[4096];
            sprintf(temp, "%s%s", home, ecmd->argv[i]+1);
            strcpy(ecmd->argv[i], temp);
        }
        if (chdir(ecmd->argv[i]) < 0) {                // hop
            fprintf(stderr, "cannot hop to %s\n", ecmd->argv[i]);
            // free(tempdir);
            // exit(1);
        }
        i++;
    }
    
    char* cwd = getcwd(NULL, 0);
    fprintf(stdout, "%s\n", cwd);
    free(cwd);
    strcpy(*prevdir, tempdir);
    free(tempdir);

    return;
}