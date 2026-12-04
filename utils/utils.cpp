#include <iostream>
#include <limits>
#include <string>
#include <cstdlib>
#include "utils.h"

void pause() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void clearScreen() {
    std::system("cls");
}

void separate(int length, std::string symbol) {
    for (int i = 0; i < length; i++) {
        std::cout << symbol;
    }
    std::cout << std::endl;
}

std::string centerString(std::string initial_string, int string_length, char fill_symbol) {
    if (initial_string.size() >= string_length) {
        return initial_string;
    }

    int total_fill = string_length - initial_string.size();
    int left_fill = total_fill / 2;
    int right_fill = total_fill - left_fill;

    return std::string(left_fill, fill_symbol) + initial_string + std::string(right_fill, fill_symbol);
}

bool readInt(int& outValue) {
    std::cin >> outValue;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    } else {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return true;
    }
}