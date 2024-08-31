#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include "commands.h"   // tree building stuff      done
#include "getcmd.h"     // getcmd                   done
#include "runcmd.h"     // runcmd                   done
#include "fork1.h"      // fork1                    done
#include "tokens.h"     // peek, gettok             done
#include "hop.h"        // hop                      done
// #include "log.h"        // log

// void* parsecmd(char *buf) {return 0;}

int main(){
    char buf[4096];
    getcwd(home, sizeof(home));

    while (getcmd(buf, sizeof(buf)) != -1) {
        // TODO: log

        buf[strlen(buf)-1] = 0; // chop \n
        char *ps = buf;
        char *es = ps + strlen(ps);

        if (peek(&ps, es, "h") && ps[1] == 'o' && ps[2] == 'p') hop(ps+3, es, home);
        else if (fork1() == 0) runcmd(parsecmd(ps));

        wait(0);
    }

    return 0;
}