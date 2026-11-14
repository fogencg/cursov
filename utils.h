#pragma once
#include <iostream>
#include <string>

namespace pvz {
    std::string hashPassword(const std::string& password);
    std::string readLine(const std::string& prompt);
    int readInt(const std::string& prompt, int minValue, int maxValue);
    double readDouble(const std::string& prompt, double minValue, double maxValue);
    bool readYesNo(const std::string& prompt);
    std::string currentDateTime();
    std::string cleanField(const std::string& value);
    void clearConsole();
    void printTableCell(const std::string& value, size_t width);
}
