https://www.youtube.com/watch?v=ubt-UjcQUYg
https://www.youtube.com/watch?v=ZjzMdsTWF0U
## how does it work?
shell will first parse an input and build a tree representation
`(pgm1 -i arg < myFile | pgm2); pgm3 arg3`
```mermaid
graph TD;
id1(";") --> id2("|");
id1(";") --> id3("EXEC\n(pgm3 arg3)");
id2("|") --> id4("<\n(myFile)");
id2("|") --> id5("EXEC\n(pgm2)");
id4("<\n(myFile)") --> id6("EXEC\n(pgm1 -i arg)");

```
`parsecmd()`: recursive descent parser
`runcmd()`: recursively walks the tree (inorder) and runs the nodes
#### basic functions used:
syscalls, fprintf, strlen, strchr
## types of nodes
```c
#define EXEC  1
#define REDIR 2
#define PIPE  3
#define LIST  4
#define BACK  5
```
### pipe
`xxx|yyy`
```
type    PIPE
left    . -> xxx
right   . -> yyy
```
### list
`xxx; yyy`
```
type    LIST
left    . -> xxx
right   . -> yyy
```
### back
~~i will change the implementation a bit, so left command is run in the background and the right command is run normally~~
nvm back only makes stuff behind the & run in bg, and the stuff after the & goes into the buffer of the next command ig? need to check back on this
`xxx & yyy`
```
type    BACK
left    . -> xxx
// right   . -> yyy
```
~~if `yyy` does not exist then right is `NULL`~~
### exec
all spaces in the buffer are replaced by `\0`, start index of each token is stored in `argv[]` and end (`\0`) in `eargv[]` 
(only the program name and its options)
```
type    EXEC
argv[]
eargv[]
```
replacing with null chr happens in a second walk, while indices happens in the first
### redir
```
type    REDIR
file[]
efile[]
mode
fd
cmd
```
`file` and `efile` are similar to `argc` and `eargc`

## basic definitions
structs: `pipecmd`, `listcmd`, `backcmd`, `execcmd`, `redircmd`
constructor functions: `pipecmd`, `listcmd`, `backcmd`, `execcmd`, `redircmd`
functions:
- `parsecmd`: \*buffer `->` \*tree
	additional functions related to recursive descent parsing
	`parseline`
	`parsepipe`
	`parseredirs`
	`parseblock`
	`parseexec`
- `nulterminate` recursively walks through the buffer and replaces stuff with `\0` where necessary
- `gettoken`: identifies where the next token occurs in the buffer
- **`main`**
	`getcmd` prints the input prompt and reads from stdin
	`runcmd` walks tree and executes
	helper functions:
		`panic` prints error msg and terminates process
		`fork1` wrapper for `fork` syscall with `panic`

### struct `cmd`
only has one field: type
every node in the tree has a pointer to struct `cmd` but when we need to look into the cmd, we typecast it to the relevant struct

for eg: if the `cmd` struct has type `EXEC`, when we need to look into the contents of the struct, we typecast it to `execcmd`
### `panic`
takes string argument
prints string to stderr
exits with code 1
### `fork1`
forks, but if `pid == -1`, panics
else returns pid
### `getcmd`
if `EOF` encountered, return -1
`getcmd` reads into the buffer
### `main`
clear file descriptors <sup><i>why?</i></sup>
define buffer, then
```php
while getcmd >= 0
	if cd
		if chdir < 0    // syscall
			stderr <- "cannot cd"
	else if fork1 == 0
		runcmd(parsecmd(buffer))
	wait
exit
```
### `[[2023114009]]`
`runcmd`: `*cmd` `->` `void`
define variables for all types of command structs (one each<sup><i>why?</i></sup>)
~~log buffer if "log" not executing in tree~~ no, do it in main
```php
if cmd == 0
	exit(1)
switch cmd type
default panic

case EXEC
	ecmd <- typecast cmd
	if argv[0] == \0
		exit(1)
	exec()
	// ^i cant use this syscall for all things tho, need to make smth that uses
	// exec syscall for system commands other than the ones given in specs
	stderr <- "exec %s failed", argv
	// ^exec changes pc so successful exec means this never gets executed, but
	// i have to do it differently because i cant use exec

case REDIR
	rcmd <- typecast cmd
	close rcmd->fd
	if open(rcmd->file, rcmd->mode) < 0   // switch the fd given in rcmd, to file
		panic "open %s failed", rcmd->file
	runcmd rcmd->cmd

case BACK
	bcmd <- typecast cmd
	if fork1 == 0
		runcmd bcmd->cmd

case LIST
	lcmd = typecast cmd
	if fork1 == 0
		runcmd left
	wait
	runcmd right

case PIPE
	// video 23:50

exit(0)
```
### `gettoken`
:`**ps(start ptr), *es(end of string), **q, **eq` `->` `int`
![[Pasted image 20240831030949.png]]
`ps` points to a variable (`s`) which points to where to begin scanning the buffer
`q` and `eq` point to where the token is found![[Pasted image 20240831031403.png]]
returns what sort of token was found
returns the character of `|`, `;`, `&`, `(` etc, `'a'` for others and `0` for end (for `>>`, it returns `'+'`)
 
outside the function, define `whitespace[] = " \t\r\n\v"` and `symbols[] = "<|>&..."`
fn:
	at the start, set `s <- *ps`
	at the end, update `*ps <- s`
	advance s till the first non-whitespace (`strchr(whitespace, *s)` = "is \*s a whitespace?")
	if q is not null, `*q <- s`
```php
s <- *ps
s++ while s<es and strchr(whitespace, *s)
if q!=NULL
	*q = s
switch q
case 0
	break
case "|();&<"
	s++
	break
case '>'
	ret <- '>'
	s++
	if *s == '>'
		ret <- '+'
		s++
	break
default
	ret <- 'a'
	s++ while s<es and s not a whitespace and s not a symbol
	break

if eq != NULL
	*eq = s
s++ while s<es and s is a whitespace
*ps <- s
return ret
```
### `peek`
:`**ps`, `*es`, `*toks` `->` `bool`
works kinda like gettoken
`s <- *ps`
advance s till non-whitespace is found
`*ps <- s`
return `strchr(toks, *s)` if `*s` isnt `NULL`
### `parsecmd`
:`*s` `->` `cmd* (ptr to tree)`
```php
char* es <- s + strlen(s)         // end of string
cmd* cmd <- parseline(&s, es)     // make tree
peek(&s, es, "")                  // hopefully, s comes to \0 at end of string
if s != es
	stderr <- "leftovers: %s\n",s // if s doesnt reach es then smth went wrong
	panic "syntax"
nulterminate(cmd)                 // walks the tree and puts \0 at req places
return cmd
```
### `parsepipe`
accepts the context free grammar: "`EXEC`" (`| PIPE)`?
calls itself recursively if it encounters `|`
*video: 19:40*
### `parseline`
:`**ps, *es -> tree
- `*cmd <- parsepipe(ps, es)`
- run a loop- if peek reaches `&`:
		`gettoken`
		`cmd <- backcmd(cmd)`
	else break out of the loop
	accepts multiple `&`s... for what reason would someone do that?? maybe i can 
- if peek reaches `;`
	  `gettoken(ps, es, 0, 0)` (why 0, 0?)
	  `cmd <- listcmd(cmd, parseline(...))` (cmd_new has `;` at root, with cmd_old as the left subtree and the rest of the thing as right)
- return `cmd`
accepts the cfg `PIPE` `&`* (`; LINE`)?
### `parseblock`
accepts cfg `(LINE) REDIR`
`REDIR` may not exist but parseredirs gets called anyway
:`**ps, *es* ` `->` `tree`
```php
if not peek("(")
	panic "parseblock"
gettoken(ps, es, 0, 0)    // why 0, 0?
cmd = parseline
if not peek(")")
	panic "syntax - missing"
gettoken(..., 0, 0)
cmd = parseredirs
return cmd
```
### `parseredirs`
: `*cmd, **ps, *es` `->` `tree`
```php
while peek("<>")
	tok <- gettoken(..., 0, 0)
	if gettoken(..., &q, &eq) != 'a'
		panic "missing file redirection"
	switch
```
