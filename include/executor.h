// Task 2.3: Executor class (declaration)
// Executor runs every command that is not a built-in, such as ls or date, in a child process.

// Include guard: stops the class being defined twice (see parser.h)
#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "command.h" // Task 2.8

class Executor
{
public:
    // run: runs a program and waits until it ends
    //   Takes  : the Command. words[0] is the program, the rest are its arguments, and outputFile is where the output should go
    //   Returns: nothing
    // cmd is not const, because execvp needs char* (an address that allows
    // changes), and a const string would give only const char*.
    void run(Command &cmd);

    // Task 3.3: runPipe: runs commands joined by | at the same time, and sends
    // the output of each one into the next. It waits until all of them end.
    // Task 3.4: it takes a list now, so there can be two or more commands
    //   Takes  : the list of commands, in the order they were typed
    //   Returns: nothing
    void runPipe(std::vector<Command> &commands);

private:
    // Task 3.3: runChild: sets up the redirection and runs the program
    //   Takes  : the Command
    //   Returns: never. The process becomes the program, or it ends.
    // It must be called only in a child. In the shell, it would replace the
    // shell itself.
    void runChild(Command &cmd);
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