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

bool saveGame(const std::string& filename, const Player& player, int currentlocation) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    file << "# Game save" << "\n";
    file << player.name << "|" << player.hp << "|"  << player.max_hp << "|"  << player.gold << "|"  << currentlocation << "\n";

    for (const auto& item : player.inventory) {
        file << item.id << "|" << item.quantity << "|" << (item.isEquipped ? 1 : 0) << "\n";
    }

    return true;
}

bool loadGame(const std::string& filename, Player& player, int& currentlocation, const ItemDB& db) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    std::string line;

    std::string name;
    std::string hpStr;
    std::string maxHpStr;
    std::string goldStr;
    std::string currentlocationStr;

    // Player loading
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') { continue; }

        std::stringstream ss(line);
        std::getline(ss, name, '|');
        std::getline(ss, hpStr, '|');
        std::getline(ss, maxHpStr, '|');
        std::getline(ss, goldStr, '|');
        std::getline(ss, currentlocationStr);

        player.name = name;
        player.hp = std::stoi(hpStr);
        player.max_hp = std::stoi(maxHpStr);
        player.gold = std::stoi(goldStr);
        currentlocation = std::stoi(currentlocationStr);

        break;
    }

    player.inventory.clear();

    std::string id;
    std::string quantityStr;
    std::string isEquippedStr;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') { continue; }

        std::stringstream ss(line);
        std::getline(ss, id, '|');
        std::getline(ss, quantityStr, '|');
        std::getline(ss, isEquippedStr);

        Item item = createItem(db, id, std::stoi(quantityStr));
        item.isEquipped = (isEquippedStr == "1");

        player.inventory.push_back(item);
    }

    return true;
}