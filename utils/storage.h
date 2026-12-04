#pragma once

#include "../types.h"

ItemDB loadItems(const std::string& filename);
Item createItem(const ItemDB& db, const std::string& id, int quantity = 1);