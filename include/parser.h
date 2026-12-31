// Task 2.1: Parser class (declaration)
// Parser splits the line the user typed into words. It does not run anything.
//
// A .h file only says what the class has. The code is in parser.cpp.

// Include guard: if this header is included twice in one file, the second copy is skipped, so the class is not defined twice.
// #ifndef = "if not defined yet", #define = "define it now", #endif = end
#ifndef PARSER_H
#define PARSER_H

// string: text that can grow
#include <string>
#include "command.h"   // Task 2.8

class Parser {
public:
    // parse: turns a line into a Pipeline (Task 3.2, it was one Command before)
    //   Takes  : the line, such as "ls -l | wc -l > a.txt"
    //   Returns: a Pipeline with 2 commands:
    //            words {"ls", "-l"}
    //            words {"wc", "-l"} and outputFile "a.txt"
    //
    // const string & : read the caller's line without copying or changing it
    // const at the end : parse does not change the Parser object
    Pipeline parse(const std::string &line) const;
};

#endif