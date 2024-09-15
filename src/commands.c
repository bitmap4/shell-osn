#include "commands.h"

#define MAXARGS 128

struct cmd *parseline(char **ps, char *es);
struct cmd *parseexec(char **ps, char *es);
struct cmd *parsepipe(char **ps, char *es);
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
    // if (buf != es) {
    //     fprintf(stderr, "leftovers: %s\n", buf);
    //     panic("syntax");
    // }
    nullterminate(cmd);
    return cmd;
}

struct cmd *parsepipe(char **ps, char *es) {
    struct cmd *cmd = parseexec(ps, es);
    if (peek(ps, es, "|")) {
        gettoken(ps, es, 0, 0);
        cmd = pipecmd(cmd, parsepipe(ps, es));
    }
    return cmd;
}

struct cmd *parseline(char **ps, char *es) {
    struct cmd *cmd = parsepipe(ps, es);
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

struct cmd *parseblock(char **ps, char *es) {
    struct cmd *cmd;
    if (!peek(ps, es, "(")) panic("parseblock");
    gettoken(ps, es, 0, 0);
    cmd = parseline(ps, es);
    if (!peek(ps, es, ")")) panic("parseblock");
    gettoken(ps, es, 0, 0);
    cmd = parseredirs(cmd, ps, es);
    return cmd;
}

struct cmd *parseredirs(struct cmd *cmd, char **ps, char *es) {
    int tok;
    char *q, *eq;
    while (peek(ps, es, "<>")) {
        tok = gettoken(ps, es, 0, 0);
        if (gettoken(ps, es, &q, &eq) != 'a') panic("missing file for redirection");
        switch (tok) {
            case '<':
                cmd = redircmd(cmd, q, eq, O_RDONLY, 0);
                break;
            case '>':
                cmd = redircmd(cmd, q, eq, O_WRONLY|O_CREAT|O_TRUNC, 1);
                break;
            case '+':
                cmd = redircmd(cmd, q, eq, O_WRONLY|O_CREAT|O_APPEND, 1);
                break;
        }
    }
    return cmd;
}

struct cmd *parseexec(char **ps, char *es) {
    char *q, *eq;
    int i = 0, tok;
    struct cmd *ret = execcmd();
    struct execcmd *cmd = (struct execcmd *)ret;
    if (peek(ps, es, "(")) return parseblock(ps, es);
    ret = parseredirs(ret, ps, es);

    for (int i=0; aliases[i][0] != NULL; i++) {
        if (strstr(*ps, aliases[i][0]) == *ps) {
            // concatenate the alias command with the rest of the command
            char *new_cmd = malloc(4096);
            strcpy(new_cmd, aliases[i][1]);
            strcat(new_cmd, *ps + strlen(*ps));
            new_cmd[strlen(new_cmd)] = 0;
            strcpy(*ps, new_cmd);
            es = *ps + strlen(*ps);
            free(new_cmd);
            break;
        }
    }

    while(!peek(ps, es, "&;|)")){
        if ((tok=gettoken(ps, es, &q, &eq)) == 0) break;
        if (tok != 'a') {
            panic("syntax");
        }
        cmd->argv[i] = q;
        cmd->eargv[i] = eq;
        i++;
        if (i >= MAXARGS) panic("too many args");
        ret = parseredirs(ret, ps, es);
    }
    cmd->argv[i] = 0;
    cmd->eargv[i] = 0;
    return ret;
}

struct cmd *execcmd() {
    struct execcmd *cmd;
    cmd = malloc(sizeof(*cmd));
    memset(cmd, 0, sizeof(*cmd));
    cmd->type = EXEC;
    return (struct cmd *)cmd;
}

struct cmd* redircmd(struct cmd *subcmd, char *file, char *efile, int mode, int fd) {
    struct redircmd *cmd;
    cmd = malloc(sizeof(*cmd));
    memset(cmd, 0, sizeof(*cmd));
    cmd->type = REDIR;
    cmd->cmd = subcmd;
    cmd->file = file;
    cmd->efile = efile;
    cmd->mode = mode;
    cmd->fd = fd;
    return (struct cmd *)cmd;
}

struct cmd *pipecmd(struct cmd *left, struct cmd *right) {
    struct pipecmd *cmd;
    cmd = malloc(sizeof(*cmd));
    memset(cmd, 0, sizeof(*cmd));
    cmd->type = PIPE;
    cmd->left = left;
    cmd->right = right;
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