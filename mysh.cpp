#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

int main() {
    string line;

    while (true) {
        // Task 1.2: show the prompt and read a line
        cout << "mysh> " << flush;
        if (!getline(cin, line)) break;

        // Task 1.3: split the line into words
        stringstream ss(line);
        vector<string> words;
        string word;
        while (ss >> word) words.push_back(word);

        if (words.empty()) continue;

        // Temporary: print the words to check the splitting
        for (string &w : words) cout << "[" << w << "]" << endl;
    }
}
