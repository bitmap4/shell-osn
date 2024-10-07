#include "rc.h"

void delete_aliases(char *aliases[1024][2]) {
    for (int i = 0; aliases[i][0] != NULL; i++) {
        free(aliases[i][0]);
        free(aliases[i][1]);
    }
}

void read_rc(char *aliases[1024][2]) {
    FILE *fd = fopen(".yotshrc", "r");
    if (fd == NULL) return;

    char buf[4096];
    int n=0;
    while (fgets(buf, 4096, fd) != NULL) {
        if (strstr(buf, "alias") == buf) {
            char *ps = buf + 5;
            char *es = ps + strlen(ps);
            char *q, *eq;
            gettoken(&ps, es, &q, &eq);
            if (q == eq) panic("invalid alias definition");
            char *alias_name = malloc(eq - q);
            strncpy(alias_name, q, eq - q);
            alias_name[eq - q] = '\0';
            ps++;
            peek(&ps, es, "");
            char *alias_cmd = malloc(4096);
            strcpy(alias_cmd, ps);
            aliases[n][0] = alias_name;
            aliases[n][1] = alias_cmd;
            aliases[n][1][strlen(alias_cmd)-1] = 0;
            n++;
        } 
        // else if (strstr(buf, "function") == buf) {
        //     char *ps = buf + 8;
        //     char *es = ps + strlen(ps);
        //     peek(&ps, es, 0, "{");
        //     peek(&ps, es, 0, 0);
            
        //     char *function = malloc(4096);
        //     char *fp = function;
        //     // read until the end of the function
        //     while (peek(&ps, es, 0, 0) != '}') {
        //         strcpy(fp, ps);
        //         fp += strlen(ps);
        //         if (fgets(buf, 4096, fd) == NULL) panic("invalid function definition");
        //     }
        // }
    }
}