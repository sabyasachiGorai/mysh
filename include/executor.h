// Task 2.3: Executor class (declaration)
// Executor runs every command that is not a built-in, such as ls or date,
// in a child process.

// Include guard: stops the class being defined twice (see parser.h)
#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "command.h"   // Task 2.8

class Executor {
public:
    // run: runs a program and waits until it ends
    //   Takes  : the Command. words[0] is the program, the rest are its
    //            arguments, and outputFile is where the output should go
    //   Returns: nothing
    //
    // cmd is not const, because execvp needs char* (an address that allows
    // changes), and a const string would give only const char*.
    void run(Command &cmd);

private:
    // Task 2.8: redirectOutput: makes fd 1 point to a file
    //   Takes: the file name
    // It must be called only in the child, so the shell keeps its own screen.
      // target (Task 2.11): the fd to change, 1 for output, 2 for errors
    void redirectOutput(const std::string &file, bool append, int target);
    // Task 2.10: redirectInput: makes fd 0 point to a file
    //   Takes: the file name
    // It must also be called only in the child.
    void redirectInput(const std::string &file);
};

#endif