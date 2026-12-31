# 🐚 mysh: a Unix shell in C++

![Language](https://img.shields.io/badge/language-C%2B%2B-blue)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20WSL-lightgrey)
![Build](https://img.shields.io/badge/build-make-green)

A lightweight Unix shell written in C++ with POSIX system calls. It supports
pipelines of any length, input/output redirection, built-in commands, Ctrl+C
handling and command history.

![mysh demo](docs/demo.png)
---

## ✨ Features

| Feature | Description |
|---|---|
| **Program execution** | Runs any program in `PATH`, with arguments |
| **Pipelines** | Connects any number of commands, such as `ls \| sort \| head -n 2` |
| **Redirection** | Supports `<`, `>`, `>>` and `2>`, alone or inside a pipeline |
| **Built-in commands** | `cd`, `pwd` and `exit` |
| **Signal handling** | Ctrl+C stops the running command and keeps the shell open |
| **Line editing and history** | Arrow keys edit the line and recall earlier commands (GNU Readline) |
| **Error reporting** | Clear messages for unknown commands and incomplete lines |
| **Script input** | Reads commands from the keyboard or from a file |

---

## 🚀 Getting started

### Prerequisites

- Linux, or Windows with WSL
- g++ and make
- GNU Readline development library

On Ubuntu or Debian:

```bash
sudo apt update
sudo apt install g++ make git libreadline-dev
```

### Installation

```bash
git clone https://github.com/sabyasachiGorai/mysh.git
cd mysh
make
```

### Running

```bash
./mysh                        # interactive mode
./mysh < tests/stage1.txt     # read commands from a file
```

Type `exit` or press Ctrl+D to close the shell. Run `make clean` to delete the
built files.

---

## 💻 Usage

Symbols must have spaces around them.

### Redirection

| Symbol | What it does | Example |
|---|---|---|
| `>` | Writes output to a file, replacing its contents | `ls > files.txt` |
| `>>` | Adds output to the end of a file | `echo hi >> log.txt` |
| `<` | Reads input from a file | `wc -l < files.txt` |
| `2>` | Writes errors to a file | `ls nofile 2> err.txt` |

They can be combined: `sort < names.txt > sorted.txt 2> err.txt`

### Pipelines

| Command | What it does |
|---|---|
| `ls \| wc -l` | Counts the files in the folder |
| `cat notes.txt \| grep linux \| wc -l` | Counts the lines that contain "linux" |
| `yes \| head -n 2` | Prints `y` twice and returns to the prompt |
| `cat notes.txt \| sort > sorted.txt` | Sorts a file into another file |

---

## 🧪 Testing

The shell is tested in two ways: automated comparison with Bash, and a memory
check with valgrind.

### Automated tests

```bash
./tests/run_tests.sh
```

The script builds the shell, runs each test file in both mysh and Bash, and
compares their output with `diff`.

```
PASS tests/stage1.txt
PASS tests/stage2.txt
PASS tests/stage3.txt
```

| File | Covers |
|---|---|
| `tests/stage1.txt` | Program execution, built-in commands, unknown commands |
| `tests/stage2.txt` | Redirection |
| `tests/stage3.txt` | Pipelines, and pipelines with redirection |

If a test fails, the lines that differ are printed. Error messages are not
compared, because Bash words them differently.

To add a test, create `tests/stage4.txt` with one command per line, ending with
`exit` and a new line. The script picks it up automatically.

### Memory check

[Valgrind](https://valgrind.org) reports memory leaks and invalid memory use.

```bash
sudo apt install valgrind
valgrind --leak-check=full --child-silent-after-fork=yes ./mysh < tests/stage3.txt
```

Expected result, near the end of the output:

```
ERROR SUMMARY: 0 errors from 0 contexts
```

The message `mysh: abcd: command not found` is expected, because the test
includes an unknown command on purpose.

---

## 🏗️ Architecture

```mermaid
flowchart TD
    A[Input line] --> B[Shell: main loop]
    B --> C[Parser: splits the line into commands]
    C --> D{Built-in command?}
    D -->|Yes| E[Builtins: run inside the shell]
    D -->|No| F[Executor: runs child processes]
    E --> B
    F --> B
```

### Program execution

1. `fork` creates a child process.
2. The child opens any redirection files with `open`, and connects them to its
   standard input, output or error with `dup2`.
3. `execvp` replaces the child with the requested program.
4. The shell waits for the child with `waitpid`.

### Pipelines

A pipeline of *n* commands uses *n - 1* pipes and *n* child processes:

```
cat --[ pipe A ]--> grep --[ pipe B ]--> wc --> terminal
```

- Each child reads from the pipe before it and writes to the pipe after it.
- All commands run at the same time.
- Every process closes the pipe ends it does not use. A reader sees the end of
  the data only when every copy of the write end is closed, so one forgotten
  copy would make it wait forever.
- The shell waits only after all children have started. Otherwise, a command
  could fill the pipe and wait for a reader that does not exist yet.

### Signal handling

Ctrl+C sends `SIGINT` to the shell and to the running command. The shell
ignores it. Each child restores the default action before `execvp`, so only the
command stops.

---

## 💡 Design decisions

| Decision | Reason |
|---|---|
| `cd` and `exit` run in the shell process | A child can change only its own folder and end only itself |
| Redirection is set up between `fork` and `execvp` | Only the child is affected, and the new program keeps the change |
| One class for each responsibility | Each part can change without affecting the others |
| Syntax errors are detected in the parser | Nothing runs if the line is not valid |
| `getline` is used when input is a file | The prompt does not appear in test output |

---

## 📁 Project structure

| Path | Contents |
|---|---|
| `include/` | Header files |
| `src/` | Source files, one for each class, and `mysh.cpp` with `main` |
| `tests/` | Test commands and the script that compares mysh with Bash |
| `Makefile` | Builds everything with `make` |

---

## ⚠️ Limitations

- Symbols need spaces around them: `ls > a.txt`, not `ls>a.txt`
- Quotes, variables and wildcards are not supported: `"a b"`, `$HOME`, `*.txt`
- One command or pipeline per line: no `;`, `&&` or `||`
- No background jobs or job control: `&`, Ctrl+Z, `fg`, `bg`
- Redirection does not apply to built-in commands, such as `pwd > a.txt`
- `cd` cannot be used inside a pipeline
- Command history is not saved after the shell closes

---

## 👤 Author

**Sabyasachi Gorai** · [github.com/sabyasachiGorai](https://github.com/sabyasachiGorai)