// Task 2.4: Shell class (declaration)
// Shell connects the other classes and runs the main loop:
// show the prompt, read a line, split it, run it, repeat.

// Include guard: stops the class being defined twice (see parser.h)
#ifndef SHELL_H
#define SHELL_H

#include "parser.h"
#include "builtins.h"
#include "executor.h"

class Shell {
public:
    // run: runs the main loop until the user types exit or presses Ctrl+D
    void run();

private:
    // Composition: a Shell has a parser, a builtins object and an executor.
    // They are created and destroyed together with the Shell.
    Parser parser;       // Task 2.1: splits the line
    Builtins builtins;   // Task 2.2: runs cd, pwd and exit
    Executor executor;   // Task 2.3: runs all other commands

    // It is private, because only the main loop needs it.
    // getPrompt: returns the prompt, such as "mysh:/tmp> "
    // It is private, because only the main loop needs it.
    std::string getPrompt() const;
};

#endif