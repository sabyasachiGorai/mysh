# mysh

A small Unix shell written in C++. I am building it step by step to learn how
processes, files and system calls work in Linux.

## Features

- Runs any installed program with arguments, such as `ls -l`
- Built-in commands: `cd`, `pwd`, `exit`
- Input, output and error redirection
- Shows the current folder in the prompt
- Clear errors for unknown commands, missing file names and files that cannot
  be opened
- Reads commands from the keyboard or from a file

## Redirection

| Symbol | What it does | Example |
|---|---|---|
| `>` | Write output to a file, replacing its contents | `ls > files.txt` |
| `>>` | Add output to the end of a file | `echo hi >> log.txt` |
| `<` | Read input from a file | `wc -l < files.txt` |
| `2>` | Write errors to a file | `ls nofile 2> err.txt` |

They can be combined: `sort < names.txt > sorted.txt 2> err.txt`

## Build and run

Needs Linux, g++ and make.

```bash
make
./mysh
```

To run commands from a file:

```bash
./mysh < tests/stage1.txt
```

To delete the built files, run `make clean`.

## How it works

1. `Parser` splits the line into words and finds any redirection symbols.
2. `Builtins` runs `cd`, `pwd` and `exit` inside the shell itself.
3. For other commands, `Executor` creates a child with `fork`. The child opens
   the files with `open`, connects them with `dup2`, and runs the program with
   `execvp`. The shell waits for it with `waitpid`.

`Shell` runs the main loop and connects these classes.

## Project structure

```
include/    header files
src/        source files
tests/      commands used for testing
Makefile
```

## Testing

The output is compared with Bash:

```bash
./mysh < tests/stage2.txt > /tmp/mine.txt
bash < tests/stage2.txt > /tmp/bash.txt
diff /tmp/mine.txt /tmp/bash.txt && echo SAME
```

Memory is checked with valgrind:

```bash
valgrind --leak-check=full --child-silent-after-fork=yes ./mysh < tests/stage2.txt
```

## Known limits

- Redirection works for programs, but not for the built-in commands
- Symbols need spaces around them: `ls > a.txt`, not `ls>a.txt`

## Not supported yet

Pipes, background jobs, quotes and variables.