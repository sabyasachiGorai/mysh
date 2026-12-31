// Task 2.4: Shell class (definition)
#include "shell.h"
// cin, cerr, endl
#include <iostream>
// string, getline
#include <string>
// getcwd, isatty, STDIN_FILENO
#include <unistd.h>
// signal, SIGINT, SIG_IGN (Task 4.2)
#include <csignal>
// free (Task 5.11)
#include <cstdlib>
// readline, add_history (Task 5.11). readline.h needs cstdio before it.
#include <cstdio>
#include <readline/readline.h>
#include <readline/history.h>

using namespace std;

// Task 1.10: make the prompt, with the current folder in it
string Shell::getPrompt() const
{
    // getcwd: writes the path of the current folder into cwd
    //   Returns: nullptr if it failed
    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd)) != nullptr)
        return "mysh:" + string(cwd) + "> ";

    // if the folder cannot be read, a plain prompt is better than none
    return "mysh> ";
}

void Shell::run()
{
    // Task 4.2: the shell itself ignores Ctrl+C
    // signal: chooses what this process does when a signal arrives
    //   Takes  : the signal, and what to do with it
    //   Returns: the old setting (we don't need it)
    // SIGINT : the signal the terminal sends when you press Ctrl+C
    // SIG_IGN: ignore it
    signal(SIGINT, SIG_IGN);
    
    // holds what the user types
    string line;

    // while (true) repeats forever; only break ends it
    while (true)
    {
        // Task 1.11: isatty: is a person typing? (0 means input is a file)
        if (isatty(STDIN_FILENO))
        {
            // Task 5.11: readline: shows the prompt and reads a line. The
            // arrow keys work inside it.
            //   Returns: the typed line, or nullptr after Ctrl+D
            char *typed = readline(getPrompt().c_str());
            if (typed == nullptr)
                break;

            line = typed;         // copy it into our own string
            add_history(typed);   // remember it for the up arrow
            free(typed);          // give back the memory readline reserved
        }
        // Task 1.2: input is a file, so read the next line of it
        // getline returns false at the end of the file
        else if (!getline(cin, line))
            break;

        // Task 3.2: it now returns a Pipeline: all the commands on the line
        Pipeline pipeline = parser.parse(line); // Task 2.1

        // Task 2.12: the line was wrong, so print why and don't run anything
        // This is checked before words.empty(), so that ">" alone also
        // shows the error.
        if (!pipeline.syntaxError.empty())
        {
            cerr << "mysh: syntax error: " << pipeline.syntaxError << endl;
            continue;
        }

        // Task 3.4: two or more commands joined by |
        // executor.runPipe is our own function, in executor.cpp
        if (pipeline.commands.size() > 1)
        {
            executor.runPipe(pipeline.commands);
            continue;
        }

        // Task 3.2: only one command, so everything below works as before
        // & makes cmd another name for the first command, not a copy of it
        Command &cmd = pipeline.commands[0];

        // empty: returns true if the vector has no items
        // continue: goes back to the start of the loop, to the next prompt
        // The user only pressed Enter. We must stop here, because the code
        // below uses cmd.words[0], which does not exist in an empty list.
        if (cmd.words.empty())
            continue;

        // Task 2.2: check the built-ins first, because they must run in the
        // shell itself and not in a child process
        // builtins.run is our own function, in builtins.cpp. It returns true
        // if the command was cd, pwd or exit.
        if (builtins.run(cmd.words))
        {
            // the command was exit, so leave the loop
            if (builtins.exitRequested())
                break;
            // it was cd or pwd and is already done, so go to the next prompt
            continue;
        }

        // Task 2.3: everything else is a program, run in a child process
        // executor.run is our own function, in executor.cpp
        executor.run(cmd);
    }
}