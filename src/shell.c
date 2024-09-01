#include <stdio.h>
#include <unistd.h>
// #include <sys/wait.h>
#include <string.h>
#include "commands.h"   // tree building stuff      done
#include "getcmd.h"     // getcmd                   done
#include "runcmd.h"     // runcmd                   done
// #include "fork1.h"      // fork1                    done
#include "tokens.h"     // peek, gettok             done
// #include "hop.h"        // hop                      done
#include "log.h"        // log

char *prevdir;

int main(){
    char buf[4096];
    getcwd(home, sizeof(home));
    prevdir = malloc(4096);
    strcpy(prevdir, "~");

    while (getcmd(buf, sizeof(buf)) != -1) {
        // TODO: log

        buf[strlen(buf)-1] = 0; // chop \n
        char *ps = buf;
        char *es = ps + strlen(ps);

        write_log(buf);

        // if (peek(&ps, es, "h") && ps[1] == 'o' && ps[2] == 'p') {
        //     hop(ps+3, es, home, &prevdir);
        // }
        // else if (fork1() == 0) runcmd(parsecmd(ps));
        peek(&ps, es, "");
        runcmd(parsecmd(ps), 1);

        // wait(0);
    }

    return 0;
}