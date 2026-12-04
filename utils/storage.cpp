#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include "storage.h"

ItemDB loadItems(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        return ItemDB{};
    }

    std::string line;
    ItemDB db;

    std::string id, typeStr, valueStr, priceStr, name, description;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') { continue; }

        std::stringstream ss(line);
        std::getline(ss, id, '|');
        std::getline(ss, typeStr, '|');
        std::getline(ss, valueStr, '|');
        std::getline(ss, priceStr, '|');
        std::getline(ss, name, '|');
        std::getline(ss, description);

        Item item;

        item.id = id;
        item.name = name;
        item.description = description;
        item.value = std::stoi(valueStr);
        item.price = std::stoi(priceStr);
        if (typeStr == "Weapon") item.type = ItemType::Weapon;
        else if (typeStr == "Potion") item.type = ItemType::Potion;
        else if (typeStr == "Misc") item.type = ItemType::Misc;
        else if (typeStr == "Quest") item.type = ItemType::Quest;
        else item.type = ItemType::Misc;

        db[item.id] = item;
    }

    return db;
}

Item createItem(const ItemDB& db, const std::string& id, int quantity) {
     if (db.count(id)) {
        Item result = db.at(id);
        result.quantity = quantity;

        return result;
     } else {
        return Item{
            .id = "null",
            .name = "Undefined item",
            .description = "Its an ERROR!",
            .type = ItemType::Misc,
        };
     }
}
