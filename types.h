#pragma once
#include <string>
#include <vector>
#include <unordered_map>

enum class ItemType {
    Weapon,
    Potion,
    Quest,
    Misc
};

struct Item {
    std::string id;
    std::string name;
    std::string description;
    ItemType type;
    int value = 0;
    int price = 0;
    int quantity = 1;
    bool isEquipped = false;
};

struct Player {
    std::string name;
    int hp = 100;
    int max_hp = 100;
    int gold = 0;
    std::vector<Item> inventory;
    int baseAttack = 5;

    void heal(int amount);
    void takeDamage(int amount);
    bool spendGold(int amount);
    void addItem(const Item& newItem);
    std::string useItem(int index);
    int getAttack() const;
};

struct Location {
        std::string name;
        std::string description;
        std::vector<int> exits;
    };

struct Size { int x, y; };

enum class Action {
    Exit,
    Move,
    Heal,
    Trade,
    Inventory,
    Invalid,
};

struct Options {
    int exitsCount = 0;
    int healOption = -1;
    int invOption = -1;
    int tradeOption = -1;

    Action resolve(int choice) const {
        if (choice == 0) return Action::Exit;
        if (choice > 0 && choice <= exitsCount) return Action::Move;
        if (choice == healOption) return Action::Heal;
        if (choice == invOption) return Action::Inventory;
        if (choice == tradeOption) return Action::Trade;
        return Action::Invalid;
    };
};

using ItemDB = std::unordered_map<std::string, Item>;