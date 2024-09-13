#include <stdio.h>
#include <unistd.h>
// #include <sys/wait.h>
#include <string.h>
#include <signal.h>
#include "commands.h"   // tree building stuff      done
#include "getcmd.h"     // getcmd                   done
#include "runcmd.h"     // runcmd                   done
// #include "fork1.h"      // fork1                    done
#include "tokens.h"     // peek, gettok             done
// #include "hop.h"        // hop                      done
#include "log.h"        // log

char *prevdir;
char prevcmd[512];

int main(){
    char buf[4096];
    prevcmd[0] = 0;
    getcwd(home, sizeof(home));
    prevdir = malloc(4096);
    strcpy(prevdir, "~");

    if (signal(SIGCHLD, sigchld_handler) == SIG_ERR) panic("signal");

    while (getcmd(buf, sizeof(buf)) != -1) {
        buf[strlen(buf)-1] = 0;
        char *ps = buf;
        char *es = ps + strlen(ps);

        write_log(buf);

        peek(&ps, es, "");
        runcmd(parsecmd(ps), 1);
    }

    return 0;
}