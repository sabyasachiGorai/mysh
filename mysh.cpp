#include <iostream>
#include <string>
#include <vector>
// getcwd (current folder) and isatty (is the input a terminal?)
#include <unistd.h>
#include "parser.h"     // Task 2.1
#include "builtins.h"   // Task 2.2
#include "executor.h"   // Task 2.3
using namespace std;

int main() {
    string line;
    char cwd[4096];      // holds the current folder's path
    Parser parser;       // Task 2.1
    Builtins builtins;   // Task 2.2
    Executor executor;   // Task 2.3

    while (true) {
        // Task 1.11: show the prompt only when a person is typing
        // isatty(STDIN_FILENO) asks Linux: "is the input attached to a terminal?"
        // It returns 1 if yes, 0 if no
        if (isatty(STDIN_FILENO)) {
            // Task 1.10: show the current folder in the prompt
            // getcwd takes a buffer and its size, and stores the current path in it
            if (getcwd(cwd, sizeof(cwd)) != nullptr)
                cout << "mysh:" << cwd << "> " << flush;
            else
                cout << "mysh> " << flush;
        }

        // Task 1.2: read a line; stop on Ctrl+D or the end of the file
        if (!getline(cin, line)) break;

        // Task 1.3: split the line into words
        vector<string> words = parser.parse(line);   // Task 2.1

        // empty line: go back to the prompt
        if (words.empty()) continue;

        // Task 2.2: let Builtins handle cd, pwd and exit
        if (builtins.run(words)) {
            if (builtins.exitRequested()) break;
            continue;
        }

        // Task 2.3: run any other command in a child process
        executor.run(words);
    }
}