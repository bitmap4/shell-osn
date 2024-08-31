#include "tokens.h"

char *whitespaces = " \t\r\n\v";
char *symbols = "<|>&;()";

int gettoken(char **ps, char *es, char **q, char **eq) {
    char *s = *ps;
    int ret;

    while (s < es && strchr(whitespaces, *s)) s++;
    if (q) *q = s;

    switch (*s) {
        case 0:
            ret = 0;
            break;
        case '|': case ';': case '(': case ')': case '<': case '&':
            ret = *s;
            s++;
            break;
        case '>':
            ret = '>';
            s++;
            if (*s == '>') {
                ret = '+';
                s++;
            }
            break;
        default:
            ret = 'a';
            while (s < es && !strchr(whitespaces, *s) && !strchr(symbols, *s)) s++;
            break;
    }

    if (eq) *eq = s;
    while (s < es && strchr(whitespaces, *s)) s++;
    *ps = s;

    return ret;
}

int peek(char **ps, char *es, char *toks) {
    char *s = *ps;

    while (s < es && strchr(whitespaces, *s)) s++;
    *ps = s;

    return *s && strchr(toks, *s);
    return 0;
}