// Task 2.3: Executor class (definition)
#include "executor.h"
// cerr, endl
#include <iostream>
// errno, ENOENT
#include <cerrno>
// perror
#include <cstdio>
// fork, execvp, _exit, dup2, close
#include <unistd.h>
// waitpid
#include <sys/wait.h>
// open and its flags (Task 2.8)
#include <fcntl.h>
using namespace std;

// Task 2.8: make fd 1 (normal output) point to a file
void Executor::redirectOutput(const string &file, bool append, int target) {
    // open: opens a file
    //   Takes  : the file name, flags saying how to open it, and the
    //            permissions to use if the file has to be created
    //   Returns: a new file descriptor, or -1 if it failed
    // O_WRONLY: open for writing only
    // O_CREAT : create the file if it does not exist
    // O_TRUNC : if it exists, empty it first
    // 0644    : the owner can read and write, everyone else can only read
        // O_APPEND: always write at the end of the file (used for >>, Task 2.9)
    // |       : joins the flags together
    int flags = O_WRONLY | O_CREAT;
    if (append) flags = flags | O_APPEND;
    else flags = flags | O_TRUNC;

    int fd = open(file.c_str(), flags, 0644);
    if (fd < 0) {
        // the file could not be opened, so end the child without running
        // the command. 1 means a general error.
        perror(file.c_str());
        _exit(1);
    }

    // dup2: makes one descriptor point to the same place as another
    //   Takes  : the descriptor to copy, and the number to copy it to
    //   Returns: the second number, or -1 if it failed
    // STDOUT_FILENO is 1. Now 1 points to the file, not to the screen.
        // Now target (1 or 2) points to the file, not to the screen.
    if (dup2(fd, target) < 0) {
        perror("dup2");
        _exit(1);
    }

    // close: closes a descriptor we no longer need
    // 1 still points to the file, so closing fd does not close the file.
    close(fd);
}
// Task 2.10: make fd 0 (normal input) point to a file
void Executor::redirectInput(const string &file) {
    // O_RDONLY: open for reading only
    // There is no O_CREAT, because the file must already exist, so we don't
    // need the permissions (0644) either.
    int fd = open(file.c_str(), O_RDONLY);
    if (fd < 0) {
        // the file could not be opened, so don't run the command
        perror(file.c_str());
        _exit(1);
    }

    // STDIN_FILENO is 0. Now 0 points to the file, not to the keyboard.
    if (dup2(fd, STDIN_FILENO) < 0) {
        perror("dup2");
        _exit(1);
    }

    // 0 still points to the file, so fd is not needed now
    close(fd);
}
void Executor::run(Command &cmd) {
    // Task 1.5: prepare the arguments
    // execvp is a C function, so it needs a list of addresses, not C++ strings.
    // char* is the address of a letter.
    vector<char*> args;

    // This loop goes through the words one by one.
    // &w[0]: the address of the word's first letter
    // push_back: adds one item to the end of a vector
    //
    // string &w (not string w) is important: without &, w would be a temporary
    // copy, and we would store the address of something that is soon destroyed.
    for (string &w : cmd.words) args.push_back(&w[0]);

    // nullptr means "no address". execvp is not told how many arguments there
    // are, so it keeps reading until it finds nullptr.
    args.push_back(nullptr);

    // Task 1.4: run the program in a child process
    // fork: makes a copy of the current process. The original is the parent,
    //       and the copy is the child.
    //   Takes  : nothing
    //   Returns: 0 in the child,
    //            the child's PID (process number) in the parent,
    //            -1 if no child could be made
    // pid_t: the number type used for PIDs
    //
    // We need fork because execvp replaces the process that calls it.
    // Without fork, it would replace the shell itself.
    pid_t pid = fork();

    // From here two processes run this same code, and pid tells them apart.
    if (pid < 0) {
        // fork failed, so there is no child
        // perror: prints why the last system call failed
        perror("fork");
    } else if (pid == 0) {
        
        
        // We are in the child.
        
        // Task 2.10: input is done first, so if the input file is missing,
        // the output file is not created or emptied
        if (!cmd.inputFile.empty()) redirectInput(cmd.inputFile);
        
        // Task 2.8: if there was a >, send the output to the file
        // It must be after fork, so only the child's output changes, and
        // before execvp, so the new program starts with fd 1 already changed.
        
        if (!cmd.outputFile.empty()) redirectOutput(cmd.outputFile, cmd.append, STDOUT_FILENO);
        // Task 2.11: STDERR_FILENO is 2. append is false, because 2> empties
        // the file first, just like >
        if (!cmd.errorFile.empty()) redirectOutput(cmd.errorFile, false, STDERR_FILENO);

        // execvp: replaces this process with another program
        //   Takes  : the program's name, and the list of arguments
        //            (the list starts with the name and ends with nullptr)
        //   Returns: nothing if it works, because this code is gone by then;
        //            -1 if it fails
        //   v = the arguments are given as a list (vector)
        //   p = it searches the folders in PATH, so "ls" works without
        //       typing /usr/bin/ls
        // args.data(): the address of the first item in the vector, which is
        //   how a C function takes a list
        execvp(args[0], args.data());

        // Task 1.9: these lines run only if execvp failed
        // errno : a number set by the last failed system call, saying why
        // ENOENT: the value that means "no such file", so no such program
        if (errno == ENOENT) cerr << "mysh: " << args[0] << ": command not found" << endl;
        // any other reason, such as "Permission denied"
        else perror(args[0]);

        // _exit: ends this process at once
        //   Takes: the exit status, a number that tells the parent how it went.
        //          0 means success. Shells use 127 for "command not found".
        // Without this line the child would go back to the main loop, and two
        // shells would be running.
        // We use _exit and not exit, because exit also does cleanup copied
        // from the parent, which could print waiting output twice.
        _exit(127);
    } else {
        // We are in the parent (the shell), and pid is the child's PID.
        // waitpid: pauses this process until a child ends
        //   Takes  : the child's PID,
        //            where to store its exit status (nullptr = not needed),
        //            options (0 = just wait normally)
        //   Returns: the child's PID, or -1 if it failed
        // Without it, the next prompt could appear before the output, and the
        // finished child would stay as a zombie.
        waitpid(pid, nullptr, 0);
    }
}