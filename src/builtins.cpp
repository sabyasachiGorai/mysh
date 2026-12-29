// Task 2.2: Builtins class (definition)
#include "builtins.h"
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
using namespace std;

// Returns true if the command was a built-in
bool Builtins::run(const vector<string> &words) {
    if (words[0] == "exit") { exitFlag = true; return true; }   // Task 1.6
    if (words[0] == "cd")   { cd(words); return true; }         // Task 1.7
    if (words[0] == "pwd")  { pwd(); return true; }             // Task 1.8
    return false;
}

bool Builtins::exitRequested() const {
    return exitFlag;
}

// Task 1.7: cd (moved here from mysh.cpp)
void Builtins::cd(const vector<string> &words) {
    const char* path;
    if (words.size() > 1) path = words[1].c_str();
    else path = getenv("HOME");

    if (path == nullptr) cerr << "cd: HOME not set" << endl;
    else if (chdir(path) != 0) perror("cd");
}

// Task 1.8: pwd (moved here from mysh.cpp)
void Builtins::pwd() {
    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd)) != nullptr) cout << cwd << endl;
    else perror("pwd");
}