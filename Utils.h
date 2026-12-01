// Utils.h
// Functions for keyboard input and time formatting.

#pragma once

#include <string>

std::string readLine(const std::string& prompt);
std::string readNonEmptyLine(const std::string& prompt);
int readInt(const std::string& prompt, int minVal, int maxVal);
std::string formatTime(int hhmm);
