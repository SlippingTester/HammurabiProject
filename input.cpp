#include "input.h"

#include <cstdlib>
#include <iostream>
#include <sstream>

std::string ReadLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::exit(0);
    }
    return line;
}

int ReadNonNegativeInt(const std::string& prompt) {
    while (true) {
        std::istringstream iss(ReadLine(prompt));
        int value;
        char extra;
        if (iss >> value && value >= 0 && !(iss >> extra)) {
            return value;
        }
        std::cout << "That is not a valid number!\n";
    }
}