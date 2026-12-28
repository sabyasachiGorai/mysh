#include <iostream>
#include <sstream>
#include <string>
#include <vector>
// perror is used from the below library and this is used to print why the last system call failed
#include <cstdio>
// to use fork, execvp this creates process runs programs and ends the child
#include <unistd.h>
// used for waitpid which helps makes the parent wait for the child 
#include <sys/wait.h>
using namespace std;

int main() {
    string line;

    while (true) {
        // Task 1.2: show the prompt and read a line
        cout << "mysh> " << flush;
        if (!getline(cin, line)) break;

        // Task 1.3: split the line into words
        stringstream ss(line);
        vector<string> words;
        string word;
        while (ss >> word) words.push_back(word);

        if (words.empty()) continue;

      // Build the argument array for execvp
        vector<char*> args;
      // &w[0] is the address where the word starts in memory.
        for (string &w : words) args.push_back(&w[0]);
        args.push_back(nullptr);

        // Run the command in a child process
        pid_t pid = fork();
        // so after the fork there are two processes one is the parent and one is the child , child will have pid as 0 and parent will have pid of child so the below thre condition is first for child process is not created and the next two one is for child and one is for parent, so when the parent process goes to the else part it waits to complete the pid process that is the child process 
        if (pid < 0) {
            perror("fork");
        } else if (pid == 0) {
        // execvp() replaces the current running process with a new program
        // the below function only accepts the address which we have stored in args before
        // this execvp executs the commands that is given like "ls", "pwd"
            execvp(args[0], args.data());
            perror(args[0]);        // runs only if execvp failed
            // end the process now, and report the number 127 (command not found)
            _exit(127);
        } else {
            // stop here until the childs ends
            waitpid(pid, nullptr, 0);
        }
    }
}
