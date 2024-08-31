#include "runcmd.h"

void runcmd(struct cmd *cmd) {
    if (cmd == 0) {
        exit(0);
    }
    switch (cmd->type) {
        default:
            panic("runcmd");
            break;
        case EXEC:
            struct execcmd *ecmd = (struct execcmd*)cmd;
            if (ecmd->argv[0] == NULL) exit(0);
            execvp(ecmd->argv[0], ecmd->argv);
            fprintf(stderr, "exec %s failed\n", ecmd->argv[0]);
            break;
        case REDIR:
        case PIPE:
            // TODO
            break;
        case LIST:
            struct listcmd *lcmd = (struct listcmd*)cmd;
            if (fork1() == 0) runcmd(lcmd->left);
            wait(0);
            runcmd(lcmd->right);
            break;
        case BACK:
            struct backcmd *bcmd = (struct backcmd*)cmd;
            if (fork1() == 0) runcmd(bcmd->cmd);
            wait(0);
            break;
    }
    exit(0);
}