#include "commands.h"

#define MAXARGS 128

struct cmd *parseline(char **ps, char *es);
struct cmd *parseexec(char **ps, char *es);
struct cmd *parsepipe(char *buf);
struct cmd *parseredirs(struct cmd *cmd, char **ps, char *es);
struct cmd *execcmd();
struct cmd *backcmd(struct cmd *left, struct cmd *right);
struct cmd *listcmd(struct cmd *left, struct cmd *right);
struct cmd *pipecmd(struct cmd *left, struct cmd *right);
struct cmd *redircmd(struct cmd *subcmd, char *file, char *efile, int mode, int fd);

void nullterminate(struct cmd *cmd) {
    if (cmd == 0) return;
    switch (cmd->type) {
        case EXEC:
            struct execcmd *ecmd = (struct execcmd*)cmd;
            for(int i=0; ecmd->argv[i]; i++) *ecmd->eargv[i] = 0;
            break;
        case REDIR:
            struct redircmd *rcmd = (struct redircmd *)cmd;
            nullterminate(rcmd->cmd);
            *rcmd->efile = 0;
            break;
        case PIPE:
        case LIST:
            struct pipecmd *pcmd = (struct pipecmd *)cmd;
            nullterminate(pcmd->left);
            nullterminate(pcmd->right);
            break;
        case BACK:
            struct backcmd *bcmd = (struct backcmd *)cmd;
            nullterminate(bcmd->left);
            nullterminate(bcmd->right);
            break;
    }
}

struct cmd *parsecmd(char *buf) {
    char *es = buf + strlen(buf);
    struct cmd *cmd = parseline(&buf, es);
    peek(&buf, es, "");
    if (buf != es) {
        fprintf(stderr, "leftovers: %s\n", buf);
        panic("syntax");
    }
    nullterminate(cmd);
    return cmd;
}

struct cmd *parseline(char **ps, char *es) {
    struct cmd *cmd = parseexec(ps, es);
    if (peek(ps, es, "&")) {
        gettoken(ps, es, 0, 0);
        cmd = backcmd(cmd, parseline(ps, es));;
    }
    if (peek(ps, es, ";")) {
        gettoken(ps, es, 0, 0);
        cmd = listcmd(cmd, parseline(ps, es));
    }
    return cmd;
}

// TODO
// parsepipe(char **ps, char *es);

struct cmd *parseexec(char **ps, char *es) {
    char *q, *eq;
    int i = 0, tok;
    struct cmd *ret = execcmd();
    struct execcmd *cmd = (struct execcmd *)ret;
    // TODO: check for open bracket -> parseblock()
    // ret = parseredirs(ret, ps, es);

    while(!peek(ps, es, "&;")){     // TODO: add support for pipes and blocks
        if ((tok=gettoken(ps, es, &q, &eq)) == 0) break;
        if (tok != 'a') {
            fprintf(stderr, "syntax error\n");
            exit(-1);
        }
        cmd->argv[i] = q;
        cmd->eargv[i] = eq;
        i++;
        if (i >= MAXARGS) panic("too many args");
        // ret = parseredirs(ret, ps, es);
    }
    cmd->argv[i] = 0;
    cmd->eargv[i] = 0;
    return ret;
}

// TODO
// parseredirs(struct cmd *cmd, char **ps, char *es);

struct cmd *execcmd() {
    struct execcmd *cmd;
    cmd = malloc(sizeof(*cmd));
    memset(cmd, 0, sizeof(*cmd));
    cmd->type = EXEC;
    return (struct cmd *)cmd;
}

struct cmd *backcmd(struct cmd *left, struct cmd *right) {
    struct backcmd *cmd;
    cmd = malloc(sizeof(*cmd));
    memset(cmd, 0, sizeof(*cmd));
    cmd->type = BACK;
    cmd->left = left;
    cmd->right = right;
    return (struct cmd *)cmd;
}

struct cmd *listcmd(struct cmd *left, struct cmd *right) {
    struct listcmd *cmd;
    cmd = malloc(sizeof(*cmd));
    memset(cmd, 0, sizeof(*cmd));
    cmd->type = LIST;
    cmd->left = left;
    cmd->right = right;
    return (struct cmd *)cmd;
}