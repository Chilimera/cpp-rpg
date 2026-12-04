#pragma once
#include <string>

void pause();
void clearScreen();
void separate(int length = 20, std::string symbol = u8"─");
std::string centerString(std::string initial_string, int string_length, char fill_symbol = ' ');
bool readInt(int& outValue);