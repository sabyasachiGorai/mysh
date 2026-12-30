// Task 2.1: Parser class (definition)
#include "parser.h"
// stringstream
#include <sstream>
using namespace std;

// Task 2.12: is this word one of the redirection symbols?
// static: this function is used only inside this file
static bool isSymbol(const string &word) {
    return word == ">" || word == ">>" || word == "<" || word == "2>";
}

// Task 1.3: split the line into words
// Task 2.8: and find the file names after >, >>, < and 2>
// Parser::parse means "the parse function that belongs to the Parser class"
Command Parser::parse(const string &line) const {
    // stringstream: lets us read from a string the same way we read from cin
    //   Here ss is filled with the text in line.
    stringstream ss(line);

    Command cmd;
    string word;

    // ss >> word: takes the next word out of ss and puts it in word
    //   It skips spaces and tabs, so extra spaces are ignored.
    //   When no words are left it counts as false, and the loop ends.
    while (ss >> word) {
        // Task 2.12: a symbol must be followed by a file name
        if (isSymbol(word)) {
            string file;
            // !(ss >> file) is true when there is no word left, as in "ls >"
            // isSymbol(file) catches "ls > > a.txt"
            if (!(ss >> file) || isSymbol(file)) {
                cmd.syntaxError = "missing file name after " + word;
                // stop reading, because the line is already wrong
                return cmd;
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

    // words[0] is the command, and the rest are its arguments
    return cmd;
}