#pragma once

#include "../types.h"

ItemDB loadItems(const std::string& filename);
Item createItem(const ItemDB& db, const std::string& id, int quantity = 1);
bool saveGame(const std::string& filename, const Player& player, int currentlocation);
bool loadGame(const std::string& filename, Player& player, int& currentlocation, const ItemDB& db);