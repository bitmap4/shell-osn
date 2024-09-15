[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/Qiz9msrr)

Watched videos and made notes for making the shell. Notes available in [./notes](notes)\
At some point, i stopped making notes, and just relied on my memory from watching the videos.

The videos were only helpful for the very basic implementation of the shell as the xv6 shell doesn't really have much functionality. So, most of the shell was made without much outside help, apart from finding out how bash implements certain stuff, like maintaining a job list.\
Some outside help I did take was:
- [Signal Handling](https://indradhanush.github.io/blog/writing-a-unix-shell-part-3/)

I also found some really nice resources that I wish i had found earlier. If I ever make a shell again, I would love to rever to these:
- [GNU C Library: Implementing a Shell](https://www.gnu.org/software/libc/manual/html_mono/libc.html#Implementing-a-Shell)
- [Lexical Analysis](https://www.cs.purdue.edu/homes/grr/SystemsProgrammingBook/Book/Chapter5-WritingYourOwnShell.pdf)

For anyone looking to build a shell, please don't use the xv6 shell for inspiration like I did. It's hard to add stuff on to it.

## Running the shell
```bash
make run
```

## Debugging
```bash
make debug
```

## Installing
```bash
make install
```
