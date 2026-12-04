#pragma once

#include <string>
#include <vector>
#include "../types.h"
#include "../utils/utils.h"

void drawPlayerHeader(const Player& player, int width);
void drawStatus(std::string& status, int width);
void drawLocationScreen(const Player& player, const std::vector<Location>& world, int current_location, std::string& status, Options& options, int width);
void openInventory(Player& player, int width);