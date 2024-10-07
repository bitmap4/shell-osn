#include "runcmd.h"

char *CMD_NAMES[] = {"hop", "log", "reveal", "proclore", "seek", "activities", "ping", "neonate", "iMan", "fg", "bg", "exit"};
void *CMD_FUNCS[] = {hop, logcmd, reveal, proclore, seek, activities, ping, neonate, iman, fg, bg, exit1};

void runcmd(struct cmd *cmd) {
    if (cmd == 0) {
        if (is_main) return;
        exit(0);
    }

    int saved_stdin = dup(0);
    int saved_stdout = dup(1);
    int pid;
    int builtin_found = 0;

    switch (cmd->type) {
        default:
            panic("runcmd");
            break;
        case EXEC:
            struct execcmd *ecmd = (struct execcmd*)cmd;
            if(!ecmd->argv[0]) return;

            time_t start = time(0);

            if (ecmd->argv[0] == NULL) break;
            for (int i = 0; i<=12; i++) {
                if (!strcmp(ecmd->argv[0], CMD_NAMES[i])) {
                    builtin_found = 1;
                    ((void (*)(char *[]))CMD_FUNCS[i])(ecmd->argv);
                }
            }
            if (builtin_found) 0;
            else if ((foreground_pid = fork1()) == 0) {
                if (!is_main) {
                    setpgrp();
                    setpgid(0,0);
                }
                signal(SIGINT, SIG_DFL);
                signal(SIGTSTP, SIG_DFL);
                // setpgid(pid, pid);
                // tcsetpgrp(STDIN_FILENO, pid);
                execvp(ecmd->argv[0], ecmd->argv);
                fprintf(stderr, "%s: command not found\n", ecmd->argv[0]);
                exit(0);
            } else if (foreground_pid < 0) panic("fork1");
            else 
            if (is_main) {
                setpgid(foreground_pid, 0);
                signal(SIGTTOU, SIG_IGN);
                tcsetpgrp(STDIN_FILENO, foreground_pid);
                waitpid(foreground_pid, 0, WUNTRACED);
                tcsetpgrp(STDIN_FILENO, getpgrp());
            } else {
                waitpid(foreground_pid, 0, WUNTRACED);
            }

            time_t end = time(0);
            int time = end - start;
            if (is_main && time > 2) sprintf(prevcmd, " %s : %ds", ecmd->argv[0], time);
            else *prevcmd = 0;
            break;
        case REDIR:
            struct redircmd *rcmd = (struct redircmd*)cmd;
            int fd = open(rcmd->file, rcmd->mode, 0644);
            if (fd < 0) {
                fprintf(stderr, "no such file or directory: %s\n", rcmd->file);
                break;
            }
            if (dup2(fd, rcmd->fd) < 0) panic("dup2");
            close(fd);
            runcmd(rcmd->cmd);
            if (dup2(saved_stdin, 0) < 0) panic("dup2");
            if (dup2(saved_stdout, 1) < 0) panic("dup2");
            break;
        case PIPE:
            struct pipecmd *pcmd = (struct pipecmd*)cmd;
            int p[2];

            if (!pcmd->left || !pcmd->right) panic("Invalid use of pipe");
            if (pcmd->left->type == EXEC && !((struct execcmd *)pcmd->left)->argv[0]) {
                fprintf(stderr, "Invalid use of pipe\n");
                break;
            }
            if (pcmd->right->type == EXEC && !((struct execcmd *)pcmd->right)->argv[0]) {
                fprintf(stderr, "Invalid use of pipe\n");
                break;
            }

            if (pipe(p) < 0) panic("pipe");
            if (fork1() == 0) {
                // Redirect stdout to the write end of the pipe
                dup2(p[1], 1);
                close(p[0]);  // Close unused read end
                close(p[1]);  // Close write end after redirection
                runcmd(pcmd->left);
                exit(0);
            }
            if (fork1() == 0) {
                // Redirect stdin to the read end of the pipe
                dup2(p[0], 0);
                close(p[0]);  // Close read end after redirection
                close(p[1]);  // Close unused write end
                runcmd(pcmd->right);
                exit(0);
            }
            close(p[0]);
            close(p[1]);
            wait(0);
            wait(0);
            break;
        case LIST:
            struct listcmd *lcmd = (struct listcmd*)cmd;
            if (fork1() == 0) {
                is_main = 0;
                runcmd(lcmd->left);
                exit(1);
            }
            wait(0);
            runcmd(lcmd->right);
            break;
        case BACK:
            struct backcmd *bcmd = (struct backcmd*)cmd;
            if ((pid = fork1()) == 0) {
                is_main = 0;
                runcmd(bcmd->left);
                exit(0);
            } else if (pid < 0) panic("fork1");
            else {
                struct execcmd *ecmd = (struct execcmd*)bcmd->left;
                int new_job_num = add_job(pid, (ecmd->type==EXEC ? ecmd->argv[0] : "")); //! only adds jobs for executables
                printf("[%d] %d\t%s\n", new_job_num, pid, jobs[new_job_num-1].cmd);
            }
            runcmd(bcmd->right);
            break;
    }
    if (!is_main) exit(0);
}