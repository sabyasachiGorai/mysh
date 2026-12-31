// Task 2.1: Parser class (definition)
#include "parser.h"
// stringstream
#include <sstream>
using namespace std;
// Task 2.12: is this word one of the special symbols?
// Task 3.2: | is added, so that "ls > | wc" is an error and does not create
// a file called |
// static: this function is used only inside this file
static bool isSymbol(const string &word) {
    return word == ">" || word == ">>" || word == "<" || word == "2>" ||
           word == "|";
}

// Task 1.3: split the line into words
// Task 2.8: and find the file names after >, >>, < and 2>
// Parser::parse means "the parse function that belongs to the Parser class"
Pipeline Parser::parse(const string &line) const {
    // stringstream: lets us read from a string the same way we read from cin
    //   Here ss is filled with the text in line.
    stringstream ss(line);

    // Task 3.2: pipeline is the whole line, and cmd is the command we are
    // filling right now
    Pipeline pipeline;
    Command cmd;
    string word;

    // ss >> word: takes the next word out of ss and puts it in word
    //   It skips spaces and tabs, so extra spaces are ignored.
    //   When no words are left it counts as false, and the loop ends.
    while (ss >> word) {
        // Task 3.2: | means the current command is complete
        // It is checked before isSymbol, because no file name comes after it.
        if (word == "|") {
            // Task 3.7: no words before |, as in "| wc" or "ls | | wc"
            if (cmd.words.empty()) {
                pipeline.syntaxError = "missing command before |";
                return pipeline;
            }
            // save the finished command in the list
            pipeline.commands.push_back(cmd);
            // Command() makes a new empty Command. Without this line, the
            // words of the first command would also stay in the second one.
            cmd = Command();
        }
        // Task 2.12: a symbol must be followed by a file name
        else if (isSymbol(word)) {
            string file;
            // !(ss >> file) is true when there is no word left, as in "ls >"
            // isSymbol(file) catches "ls > > a.txt"
            if (!(ss >> file) || isSymbol(file)) {
                pipeline.syntaxError = "missing file name after " + word;
                // stop reading, because the line is already wrong
                return pipeline;
            }

            // save the name in the right place. The file itself is opened
            // later, in executor.cpp.
            if (word == "<") {
                cmd.inputFile = file;               // Task 2.10
            } else if (word == "2>") {
                cmd.errorFile = file;               // Task 2.11
            } else {
                cmd.outputFile = file;              // Task 2.8
                // Task 2.9: true for >>, false for >
                cmd.append = (word == ">>");
            }
        } else {
            // not a symbol, so it is the command or one of its arguments
            // push_back: adds one item to the end of a vector
            cmd.words.push_back(word);
        }
    }
    
    // Task 3.7: nothing after the last |, as in "ls |"
    // pipeline.commands is not empty only if there was a | in the line. We
    // check it because an empty line also has no words, and is not an error.
    if (!pipeline.commands.empty() && cmd.words.empty()) {
        pipeline.syntaxError = "missing command after |";
        return pipeline;
    }
    
    // Task 3.2: the last command has no | after it, so it is saved here
    // This also means there is always at least one command in the list, even
    // for an empty line (then its words are empty).
    pipeline.commands.push_back(cmd);
    return pipeline;
}