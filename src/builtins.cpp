// Task 2.2: Builtins class (definition)
#include "builtins.h"
// cout, cerr, endl
#include <iostream>
// perror
#include <cstdio>
// getenv
#include <cstdlib>
// chdir, getcwd
#include <unistd.h>
using namespace std;

bool Builtins::run(const vector<string> &words) {
    // The first word is always the command, so we compare only words[0].
    // We return true even if cd or pwd fails: it was still a built-in,
    // so the shell must not try to run it again as a program.
    if (words[0] == "exit") { exitFlag = true; return true; }   // Task 1.6
    if (words[0] == "cd")   { cd(words); return true; }         // Task 1.7
    if (words[0] == "pwd")  { pwd(); return true; }             // Task 1.8

    // not a built-in, so the Executor should run it
    return false;
}

bool Builtins::exitRequested() const {
    return exitFlag;
}

// Task 1.7: change the current folder
void Builtins::cd(const vector<string> &words) {
    // const char* is a C-style string: the address of its first letter.
    // chdir below is a C function, so it needs this and not a C++ string.
    const char* path;

    // words.size(): how many words there are. More than 1 means a folder
    // was typed after cd.
    //
    // c_str: gives the C-style version of a C++ string
    //   Returns: the address of the string's first letter
    //
    // getenv: reads an environment variable (a named value every process has)
    //   Takes  : the variable's name
    //   Returns: its value, or nullptr if it is not set
    //   HOME holds the path of the user's home folder, so plain "cd" goes there.
    if (words.size() > 1) path = words[1].c_str();
    else path = getenv("HOME");

    // nullptr means "no address". chdir must not be given nullptr.
    // cerr: prints like cout, but to the error output, so errors stay
    //       separate from normal output
    // endl: ends the line
    if (path == nullptr) cerr << "cd: HOME not set" << endl;

    // chdir: changes the current folder of this process (the shell)
    //   Takes  : the path of the folder
    //   Returns: 0 if it worked, -1 if it failed
    //   It runs here, while the condition is being checked.
    //
    // perror: prints why the last system call failed
    //   Takes  : a word to print first
    //   Example: perror("cd") prints "cd: No such file or directory"
    else if (chdir(path) != 0) perror("cd");
}

// Task 1.8: print the current folder
void Builtins::pwd() {
    // char cwd[4096]: space for up to 4096 characters, where getcwd will
    // write the path
    char cwd[4096];

    // getcwd ("get current working directory"): finds the current folder
    //   Takes  : the space to write the path in, and the size of that space
    //   Returns: the address of that space, or nullptr if it failed
    // sizeof(cwd): the size of cwd in bytes, which is 4096. It stops getcwd
    //   from writing past the end.
    if (getcwd(cwd, sizeof(cwd)) != nullptr) cout << cwd << endl;
    else perror("pwd");
}