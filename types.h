#pragma once
#include <string>
#include <vector>

enum class ItemType {
    Weapon,
    Potion,
    Quest,
    Misc
};

struct Item {
    std::string name;
    std::string description;
    ItemType type;
    int value = 0;
    int price = 0;
    int quantity = 1;
};

struct Player {
    std::string name;
    int hp = 100;
    int max_hp = 100;
    int gold = 0;
    std::vector<Item> inventory;

    void heal(int amount);
    void takeDamage(int amount);
    bool spendGold(int amount);
    void addItem(const Item& newItem);
    std::string useItem(int index);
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