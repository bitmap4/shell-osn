#ifndef TOKENS_H
#define TOKENS_H

#include <string.h>

extern char *whitespaces;
extern char *symbols;

int peek(char **ps, char *es, char *toks);
int gettoken(char **ps, char *es, char **q, char **eq);

#endif // TOKENS_H