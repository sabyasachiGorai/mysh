# mysh

A small Unix shell written in C++. I am building it step by step to learn how
processes and system calls work in Linux.

## Features

- Runs any installed program with arguments, such as `ls -l`
- Built-in commands: `cd`, `pwd`, `exit`
- Shows the current folder in the prompt
- Clear error for unknown commands
- Reads commands from the keyboard or from a file

## Build and run

Needs Linux and g++.

```bash
g++ -Wall mysh.cpp -o mysh
./mysh
```

To run commands from a file:

```bash
./mysh < test.txt
```

## How it works

1. Read a line and split it into words.
2. Run built-in commands inside the shell itself.
3. For other commands, create a child with `fork`, run the program with
   `execvp`, and wait for it with `waitpid`.

## Not supported yet

Redirection, pipes, background jobs, quotes and variables.
