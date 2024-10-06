#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <termios.h>
#include <stdlib.h>
#include <errno.h> //! remove
#include "commands.h"
#include "getcmd.h"
#include "runcmd.h"
#include "tokens.h"
#include "log.h"
#include "rc.h"
#include "jobs.h"

char *prevdir;
char prevcmd[512];
struct job jobs[MAX_JOBS];
int foreground_pid;
int is_main = 1;
jmp_buf env;
char *aliases[1024][2];

int main(){
    char buf[4096];
    prevcmd[0] = 0;
    foreground_pid = 0;
    getcwd(home, sizeof(home));
    prevdir = malloc(4096);
    strcpy(prevdir, "~");

    strcat(LOG_FILE_PATH, home);
    strcat(LOG_FILE_PATH, LOG_FILE);

    struct termios t;
    tcgetattr(STDIN_FILENO, &t);
    t.c_cc[VSUSP] = _POSIX_VDISABLE; // Disable the suspend signal (Ctrl+Z)
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
    if (signal(SIGCHLD, sigchld_handler) == SIG_ERR) panic("signal");
    if (signal(SIGINT, sigint_handler) == SIG_ERR) panic("signal");
    if (signal(SIGTSTP, SIG_IGN) == SIG_ERR) panic("signal");
    if (signal(SIGTTOU, SIG_IGN) == SIG_ERR) panic("signal");

    if (sigsetjmp(env,1) == 42) {
        printf("\n");
    }

    read_rc(aliases);

    while (getcmd(buf, sizeof(buf)) != -1) {
        // buf[strlen(buf)-1] = 0;
        char *ps = buf;
        char *es = ps + strlen(ps);

        write_log(buf);

        peek(&ps, es, "");
        runcmd(parsecmd(ps));
    }

    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid) {
            kill(jobs[i].pid, SIGKILL);
            memset(&jobs[i], 0, sizeof(struct job));
        }
    }

    delete_aliases(aliases);
    return 0;
}