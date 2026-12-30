// Task 2.8: Command struct
// Holds everything the shell needs to know about one command.
// Parser fills it, and Executor uses it.

// Include guard: stops the struct being defined twice (see parser.h)
#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <vector>

// struct: like a class, but its members are public by default.
// We use it here because Command only holds data and has no functions.
struct Command {
    // the program and its arguments, such as {"ls", "-l"}
    std::vector<std::string> words;

    // the file name after >, or empty if there is no >
    std::string outputFile;
    // Task 2.9: true for >> (add to the end), false for > (empty it first)
    bool append = false;
    // Task 2.10: the file name after <, or empty if there is no <
    std::string inputFile;

    // Task 2.11: the file name after 2>, or empty if there is no 2>
    std::string errorFile;
    
    // Task 2.12: what is wrong with the line, or empty if it is fine
    std::string syntaxError;
};

#endif