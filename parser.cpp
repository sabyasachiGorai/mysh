// Task 2.1: Parser class (definition)
#include "parser.h"
#include <sstream>
using namespace std;

// Task 1.3: split the line into words (moved here from mysh.cpp)
vector<string> Parser::parse(const string &line) const {
    stringstream ss(line);
    vector<string> words;
    string word;
    while (ss >> word) words.push_back(word);
    return words;
}