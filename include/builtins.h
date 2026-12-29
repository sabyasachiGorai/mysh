// Task 2.2: Builtins class (declaration)
#ifndef BUILTINS_H
#define BUILTINS_H

#include <string>
#include <vector>

class Builtins {
public:
    bool run(const std::vector<std::string> &words);
    bool exitRequested() const;

private:
    bool exitFlag = false;
    void cd(const std::vector<std::string> &words);
    void pwd();
};

#endif