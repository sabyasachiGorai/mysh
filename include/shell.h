// Task 2.4: Shell class (declaration)
#ifndef SHELL_H
#define SHELL_H

#include "parser.h"
#include "builtins.h"
#include "executor.h"

class Shell {
public:
    // Runs the main loop until exit or Ctrl+D
    void run();

private:
    Parser parser;       // Task 2.1
    Builtins builtins;   // Task 2.2
    Executor executor;   // Task 2.3

    void showPrompt() const;
};

#endif