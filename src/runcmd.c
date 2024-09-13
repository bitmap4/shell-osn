#include "runcmd.h"

struct job {
    pid_t pid;
    int job_id;
    char status[20];
    char cmd[128];
};
struct job jobs[128];
int job_number = 1;

void sigchld_handler(int sig) {
    int status;
    pid_t pid;
    // print "process_name ended normally/abruptly (pid)""
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        // get process name from pid
        char proc_path[2048];
        sprintf(proc_path, "/proc/%d/comm", pid);
        FILE *process = fopen(proc_path, "r");
        if (process) {
            char proc_name[2048];
            fgets(proc_name, sizeof(proc_name), process);
            proc_name[strlen(proc_name)-1] = 0;
            fclose(process);
            if (WIFEXITED(status)) {
                printf("%s ended normally (%d)\n", proc_name, pid);
            } else {
                printf("%s ended abruptly (%d)\n", proc_name, pid);
            }
        }
    }
}

void runcmd(struct cmd *cmd, int is_main) {
    if (cmd == 0) {
        if (is_main) return;
        exit(0);
    }

    int saved_stdin = dup(0);
    int saved_stdout = dup(1);

    switch (cmd->type) {
        default:
            panic("runcmd");
            break;
        case EXEC:
            struct execcmd *ecmd = (struct execcmd*)cmd;
            if(!ecmd->argv[0]) return;

            time_t start = time(0);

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
            runcmd(rcmd->cmd, is_main);
            if (dup2(saved_stdin, 0) < 0) panic("dup2");
            if (dup2(saved_stdout, 1) < 0) panic("dup2");
            break;
        case PIPE:
            struct pipecmd *pcmd = (struct pipecmd*)cmd;
            int p[2], left_success=0;
            if (pipe(p) < 0) panic("pipe");
            if (fork1() == 0) {
                // Redirect stdout to the write end of the pipe
                dup2(p[1], 1);
                close(p[0]);  // Close unused read end
                close(p[1]);  // Close write end after redirection
                if (!pcmd->left) panic("Invalid use of pipe");
                if (pcmd->left->type == EXEC && !((struct execcmd *)pcmd->left)->argv[0]) panic("Invalid use of pipe");
                left_success = 1;
                runcmd(pcmd->left, is_main);
                exit(0);
            }
            if (left_success && fork1() == 0) {
                // Redirect stdin to the read end of the pipe
                dup2(p[0], 0);
                close(p[0]);  // Close read end after redirection
                close(p[1]);  // Close unused write end
                if (!pcmd->right) panic("Invalid use of pipe");
                if (pcmd->right->type == EXEC && !((struct execcmd *)pcmd->right)->argv[0]) panic("Invalid use of pipe");
                runcmd(pcmd->right, is_main);
                exit(0);
            }
            close(p[0]);
            close(p[1]);
            wait(0);
            wait(0);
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
            if ((pid = fork1()) == 0) {
                runcmd(bcmd->left, 0);
                exit(0);
            }
            printf("[%d] %d\n", job_number++, pid);
            runcmd(bcmd->right, 1);
            break;
    }
    if (!is_main) exit(0);
}