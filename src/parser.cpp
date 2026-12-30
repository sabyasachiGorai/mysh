// Task 2.1: Parser class (definition)
#include "parser.h"
// stringstream
#include <sstream>
using namespace std;

// Task 1.3: split the line into words
// Task 2.8: and find the file name after >
// Parser::parse means "the parse function that belongs to the Parser class"
Command Parser::parse(const string &line) const
{
    // stringstream: lets us read from a string the same way we read from cin
    //   Here ss is filled with the text in line.
    stringstream ss(line);

    Command cmd;
    string word;

    // ss >> word: takes the next word out of ss and puts it in word
    //   It skips spaces and tabs, so extra spaces are ignored.
    //   When no words are left it counts as false, and the loop ends.
    while (ss >> word)
    {
        if (word == ">" || word == ">>")
        {
            // Task 2.8: the next word is the file name, not an argument,
            // so it goes into outputFile and ls never sees it
            // Task 2.9: remember which one it was
            // (word == ">>") is itself true or false, so we can store it
            cmd.append = (word == ">>");
            ss >> cmd.outputFile;
        }
        else if (word == "<")
        {
            // Task 2.10: the next word is the file to read input from
            ss >> cmd.inputFile;
        }
        else if (word == "2>")
        {
            // Task 2.11: save the name of the file for errors
            ss >> cmd.errorFile;
        }
        else
        {
            // push_back: adds one item to the end of a vector
            cmd.words.push_back(word);
        }
    }

    // words[0] is the command, and the rest are its arguments
    return cmd;
}