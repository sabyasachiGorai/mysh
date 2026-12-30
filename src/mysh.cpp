// The program starts here. main only starts the shell;
// all the work is done by the Shell class.
#include "shell.h"   // Task 2.4

// main: the function Linux runs first when you type ./mysh
//   Returns: the exit status of the whole program
int main() {
    // creates the shell, along with the parser, builtins and executor in it
    Shell shell;

    // runs the main loop, which is in shell.cpp
    // It returns only when the user types exit or presses Ctrl+D.
    shell.run();

    // 0 means the program ended without problems
    return 0;
}