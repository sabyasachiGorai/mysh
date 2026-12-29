// Task 2.3: Executor class (declaration)
#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <string>
#include <vector>

class Executor {
public:
    // Runs a program (first word) with its arguments (remaining words)
    void run(std::vector<std::string> &words);
};

#endif