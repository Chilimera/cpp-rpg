#include <algorithm>
#include "types.h"

void Player::heal(int amount) {
    hp = std::min(max_hp, hp + amount);
}

void Player::takeDamage(int amount) {
    hp = std::max(0, hp - amount);
}

bool Player::spendGold(int amount) {
    if (gold < amount) {
        return false;
    } else {
        gold -= amount;
        return true;
    }
}

void Player::addItem(const Item& newItem) {
    for (auto& item : inventory) {
        if (item.name == newItem.name) {
            item.quantity += newItem.quantity;
            return;
        }
    }
    inventory.push_back(newItem);
}

std::string Player::useItem(int index) {
    if (index < 0 || index >= inventory.size()) return "Incorrect choice!";

    switch (inventory[index].type) {
    case ItemType::Potion:
        if (hp >= max_hp) {
            return "You're already on max hp!";
        } else {
            int healed = inventory[index].value;

            heal(healed);
            
            if (inventory[index].quantity == 1) {
                inventory.erase(inventory.begin() + index);
            } else {
                inventory[index].quantity--;
            }
            return "Healed " + std::to_string(healed) + " hp!";
        }
    
    case ItemType::Weapon:
        if (inventory[index].isEquipped == true) {
            inventory[index].isEquipped = false;

            return "Unequipped " + inventory[index].name + ".";
        } else {
            for (auto& item : inventory) {
                if (item.type == ItemType::Weapon) {
                    item.isEquipped = false;
                }
            }

            inventory[index].isEquipped = true;
            return "Equipped " + inventory[index].name + ".";
        }
    
    default:
        return "You can't use this item.";
    } 
}

int Player::getAttack() const {
    for (const auto& item : inventory) {
        if (item.type == ItemType::Weapon && item.isEquipped) {
            return baseAttack + item.value;
        }
    }
    
    return baseAttack;
}