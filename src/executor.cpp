// Task 2.3: Executor class (definition)
#include "executor.h"
#include <iostream>
// errno and ENOENT, to know why a system call failed
#include <cerrno>
// perror, to print why the last system call failed
#include <cstdio>
// fork, execvp, _exit (processes)
#include <unistd.h>
// waitpid, which makes the parent wait for the child
#include <sys/wait.h>
using namespace std;

void Executor::run(vector<string> &words) {
    // Tasks 1.4 and 1.5: run a program with its arguments
    // Build the argument array for execvp
    vector<char*> args;
    // &w[0] is the address where the word starts in memory
    for (string &w : words) args.push_back(&w[0]);
    // nullptr marks the end of the list
    args.push_back(nullptr);

    // Run the command in a child process
    pid_t pid = fork();

    // After fork there are two processes, the parent and the child.
    // pid < 0  : fork failed, no child was created
    // pid == 0 : we are in the child
    // pid > 0  : we are in the parent, and pid is the child's PID
    if (pid < 0) {
        perror("fork");
    } else if (pid == 0) {
        // execvp replaces the child with a new program, such as "ls" or "date".
        // It accepts only addresses, which we stored in args above.
        execvp(args[0], args.data());

        // Task 1.9: the lines below run only if execvp failed
        // errno holds the reason. ENOENT means no such program exists
        if (errno == ENOENT) cerr << "mysh: " << args[0] << ": command not found" << endl;
        // any other reason, such as "Permission denied"
        else perror(args[0]);
        // end the child now with exit status 127 (command not found)
        _exit(127);
    } else {
        // the parent stops here until the child ends
        waitpid(pid, nullptr, 0);
    }
}