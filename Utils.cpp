// Utils.cpp
// Functions for keyboard input and time formatting.
//
//   readLine         - reads one line of text
//   readNonEmptyLine - reads one line, asks again if it is empty
//   readInt          - reads a number from minVal to maxVal, asks again if the input is wrong
//   formatTime       - turns 930 into "09:30" and -1 into "none"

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

string readNonEmptyLine(const string& prompt) {
    while (true) {
        string line = readLine(prompt);
        if (line.find_first_not_of(' ') != string::npos) {
            return line;
        }
        cout << "Input cannot be empty.\n";
    }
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

string formatTime(int hhmm) {
    if (hhmm < 0) {
        return "none";
    }
    string hours = to_string(hhmm / 100);
    string minutes = to_string(hhmm % 100);
    if (hours.size() == 1) {
        hours = "0" + hours;
    }
    if (minutes.size() == 1) {
        minutes = "0" + minutes;
    }
    return hours + ":" + minutes;
}
