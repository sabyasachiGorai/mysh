// Task 2.4: Shell class (definition)
#include "shell.h"
// cin, cout, flush
#include <iostream>
// string, getline
#include <string>
// getcwd, isatty, STDIN_FILENO
#include <unistd.h>
// signal, SIGINT, SIG_IGN (Task 4.2)
#include <csignal>

using namespace std;

void Shell::showPrompt() const
{
    // Task 1.11: show the prompt only when a person is typing
    // isatty: checks whether an input or output is connected to a terminal
    //   Takes  : its number. STDIN_FILENO is 0, the number of normal input
    //   Returns: 1 if it is a terminal, 0 if not
    // When commands come from a file, there is no prompt, so the output
    // stays clean and is easy to compare in tests.
    if (!isatty(STDIN_FILENO))
        return;

    // Task 1.10: show the current folder in the prompt
    // char cwd[4096]: space for up to 4096 characters, where getcwd will
    // write the path
    char cwd[4096];

    // getcwd ("get current working directory"): finds the current folder
    //   Takes  : the space to write the path in, and the size of that space
    //   Returns: the address of that space, or nullptr if it failed
    // sizeof(cwd): the size of cwd in bytes, which is 4096
    // We call it every time, because cd may have changed the folder.
    //
    // flush: makes the text appear at once. cout may hold text back for a
    //   while, and there is no endl after the prompt to push it out.
    if (getcwd(cwd, sizeof(cwd)) != nullptr)
        cout << "mysh:" << cwd << "> " << flush;
    // if the folder cannot be read, a plain prompt is better than none
    else
        cout << "mysh> " << flush;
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
        showPrompt();

        // Task 1.2: read a line
        // getline: reads a whole line, including its spaces
        //   Takes  : where to read from (cin = normal input), and the string
        //            to put the line in
        //   Returns: something that counts as true if a line was read, and
        //            false if there is no more input
        // There is no more input after Ctrl+D or at the end of a file.
        // We don't use cin >> line, because it stops at the first space.
        // break: leaves the loop, which ends the shell
        if (!getline(cin, line))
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