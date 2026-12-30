// Task 2.2: Builtins class (declaration)
// Built-ins are commands the shell runs itself, without making a new process.
// cd and exit must be built-ins: a child process can only change its own
// folder or end itself, so the shell would stay as it was.

// Include guard: stops the class being defined twice (see parser.h)
#ifndef BUILTINS_H
#define BUILTINS_H

#include <string>
#include <vector>

class Builtins {
public:
    // run: runs the command if it is a built-in
    //   Takes  : the list of words (it must have at least one word)
    //   Returns: true if it was a built-in and was handled here,
    //            false if it is not a built-in and must be run as a program
    bool run(const std::vector<std::string> &words);

    // exitRequested: tells the main loop whether the user typed exit
    //   Returns: true if exit was typed, false otherwise
    bool exitRequested() const;

private:
    // Becomes true when the user types exit. We need it because break works
    // only inside a loop, and the loop is in Shell, not in this class.
    bool exitFlag = false;

    // cd : changes the current folder
    // pwd: prints the current folder
    // They are private, because other classes should only use run().
    void cd(const std::vector<std::string> &words);
    void pwd();
};

#endif