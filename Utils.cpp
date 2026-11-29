#include "Utils.h"

#include <cstdlib>
#include <iostream>

using namespace std;

string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        exit(0);
    }
    return line;
}

int readInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        string line = readLine(prompt);
        bool ok = !line.empty() && line.size() <= 9;
        for (char c : line) {
            if (c < '0' || c > '9') {
                ok = false;
            }
        }
        if (ok) {
            int value = stoi(line);
            if (value >= minVal && value <= maxVal) {
                return value;
            }
        }
        cout << "Please enter a number from " << minVal << " to " << maxVal << ".\n";
    }
}
