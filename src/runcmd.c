#include "runcmd.h"

void runcmd(struct cmd *cmd) {
    if (cmd == 0) {
        if (is_main) return;
        exit(0);
    }

    int saved_stdin = dup(0);
    int saved_stdout = dup(1);
    int pid;
    int temp_is_main;

    switch (cmd->type) {
        default:
            panic("runcmd");
            break;
        case EXEC:
            struct execcmd *ecmd = (struct execcmd*)cmd;
            if(!ecmd->argv[0]) return;

            time_t start = time(0);

            if (ecmd->argv[0] == NULL) break;
            else if (!strcmp(ecmd->argv[0], "hop")) {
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
            else if (!strcmp(ecmd->argv[0], "activities")) {
                activities();
            }
            else if (!strcmp(ecmd->argv[0], "ping")) {
                ping(ecmd->argv);
            }
            else if (!strcmp(ecmd->argv[0], "neonate")) {
                neonate(ecmd->argv);
            }
            else if (!strcmp(ecmd->argv[0], "iMan")) {
                iman(ecmd->argv);
            }
            else if (!strcmp(ecmd->argv[0], "fg")) {
                fg(ecmd->argv);
            }
            else if (!strcmp(ecmd->argv[0], "bg")) {
                bg(ecmd->argv);
            }
            else if (!strcmp(ecmd->argv[0], "exit")) {
                for (int i = 0; i < MAX_JOBS; i++) {
                    if (jobs[i].pid) {
                        kill(jobs[i].pid, SIGKILL);
                        memset(&jobs[i], 0, sizeof(struct job));
                    }
                }
                if (ecmd->argv[1]) exit(atoi(ecmd->argv[1]));
                else exit(0);
            }
            else if ((foreground_pid = fork1()) == 0) {
                if (!is_main) {
                    setsid();
                    // fclose(stdin);
                    // fclose(stdout);
                    // fclose(stderr);
                }
                signal(SIGINT, SIG_DFL);
                signal(SIGTSTP, SIG_DFL);
                // setpgid(pid, pid);
                // tcsetpgrp(STDIN_FILENO, pid);
                execvp(ecmd->argv[0], ecmd->argv);
                fprintf(stderr, "%s: command not found\n", ecmd->argv[0]);
                exit(0);
            } else if (foreground_pid < 0) panic("fork1");
            else wait(0);
            // tcsetpgrp(STDIN_FILENO, shell_pgid);
            foreground_pid = 0;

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