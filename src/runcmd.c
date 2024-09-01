#include "runcmd.h"

int job_number = 1;

// void sigchld_handler(int sig) {
//     int status;
//     pid_t pid;
//     while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
//         printf("[%d] Done %d\n", job_number++, pid);
//     }
// }

void runcmd(struct cmd *cmd, int is_main) {
    if (cmd == 0) {
        if (is_main) return;
        exit(0);
    }
    switch (cmd->type) {
        default:
            panic("runcmd");
            break;
        case EXEC:
            struct execcmd *ecmd = (struct execcmd*)cmd;
            if(!ecmd->argv[0]) return;
            if (!strcmp(ecmd->argv[0], "hop")) {
                if (is_main) hop(ecmd, home, &prevdir);
                else panic("hop failed: tried to hop in forked process");
            }
            else if (!strcmp(ecmd->argv[0], "log")) {
                logcmd(ecmd->argv);
            }
            else if (!strcmp(ecmd->argv[0], "reveal")) {
                reveal(ecmd->argv);
            }
            else if (!strcmp(ecmd->argv[0], "proclore")) {
                proclore(ecmd->argv);
            }
            else if (!strcmp(ecmd->argv[0], "seek")) {
                seek(ecmd->argv);
            }
            else if (fork1() == 0) {
                if (ecmd->argv[0] == NULL) exit(0);
                execvp(ecmd->argv[0], ecmd->argv);
                fprintf(stderr, "%s: command not found\n", ecmd->argv[0]);
            }
            wait(0);
        case REDIR:
        case PIPE:
            // TODO
            break;
        case LIST:
            struct listcmd *lcmd = (struct listcmd*)cmd;
            if (fork1() == 0) 
                runcmd(lcmd->left, 0);
            wait(0);
            runcmd(lcmd->right, 1);
            break;
        case BACK:
            struct backcmd *bcmd = (struct backcmd*)cmd;
            int pid;
            if ((pid = fork1()) == 0) runcmd(bcmd->left, 0);
            printf("[%d] %d\n", job_number++, pid);
            runcmd(bcmd->right, 1);
            break;
    }
    if (!is_main) exit(0);
}