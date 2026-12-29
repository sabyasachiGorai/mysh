#include <iostream>
#include <sstream>
#include <string>
#include <vector>
// perror is used from the below library and this is used to print why the last system call failed
#include <cstdio>
// fork, execvp, _exit (processes) and chdir, getcwd (current folder)
#include <unistd.h>
// used for waitpid which helps makes the parent wait for the child 
#include <sys/wait.h>
// errno and ENOENT, to know why a system call failed
#include<cerrno>

#include <cstdlib>
using namespace std;

int main() {
    string line;
    char cwd[4096];                 // holds the current folder's path

    while (true) {
        // Task 1.10: show the current folder in the prompt
        // getcwd is a function which takes the buffer pointer and its size, where we will store the current path
        // Task 1.11: show the prompt only when a person is typing
        // satty(0) asks Linux: "is connection 0 attached to a terminal?" It returns: 1 if yes, 0 if no
        if(isatty(STDIN_FILENO)){
          if (getcwd(cwd, sizeof(cwd)) != nullptr)
              cout << "mysh:" << cwd << "> " << flush;
          else
              cout << "mysh> " << flush;
        }    
        // Task 1.2: show the prompt and read a line
        //cout << "mysh> " << flush;
        if (!getline(cin, line)) break;

        // Task 1.3: split the line into words
        stringstream ss(line);
        vector<string> words;
        string word;
        while (ss >> word) words.push_back(word);

        if (words.empty()) continue;
        
        // Task 1.6: Built-in: exit
        if (words[0] == "exit") break;

        // Task 1.7: Built-in: cd
        // first word we type is always the command and second is the argument we want the command that is why we are doing words[0]
        if (words[0] == "cd") {
            const char* path;
            if (words.size() > 1) path = words[1].c_str();
            // getenv reads an environment variable; HOME holds the user's home folder path
            else path = getenv("HOME");

            if (path == nullptr) cerr << "cd: HOME not set" << endl;
            // perror is a function defined in <stdio.h> that prints a human readable system error message to the standard error stream, when a linux system call fails or library function fails 
            else if (chdir(path) != 0) perror("cd");
            continue;
        }
        // Task 1.8: pwd
        if (words[0] == "pwd") {
            if (getcwd(cwd, sizeof(cwd)) != nullptr) cout << cwd << endl;
            else perror("pwd");
            continue;
        }
        
      // Build the argument array for execvp
      // Tasks 1.4 and 1.5: run a program with its arguments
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
        // this execvp executs the commands that is given like "ls", "date"
            execvp(args[0], args.data());
            // errno holds the reason it failed. ENOENT means no such program exists
            if (errno == ENOENT) cerr << "mysh: " << args[0] << ": command not found" << endl;
            else perror(args[0]); // runs only if execvp failed for other reason except "no such program exist"
            // end the process now, and report the number 127 (command not found)
            _exit(127);
        } else {
            // stop here until the childs ends
            waitpid(pid, nullptr, 0);
        }
    }
}
