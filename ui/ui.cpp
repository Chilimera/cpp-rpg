#include <string>
#include <vector>
#include <iostream>
#include "../types.h"
#include "../utils/utils.h"
#include "ui.h"

void drawPlayerHeader(const Player& player, int width) {
    clearScreen();
    std::string Label = player.name + " | Hp: " + std::to_string(player.hp) + "/" + std::to_string(player.max_hp) + " | ATK: " + std::to_string(player.getAttack()) + " | Gold: " + std::to_string(player.gold);
    std::cout << centerString(Label, width) << std::endl;
    separate(width);
};

void drawStatus(std::string& status, int width) {
    if (!status.empty()) {
        std::cout << centerString(status, width) << std::endl;
        separate(width, "-");
        status.clear();
    }
};

void drawLocationScreen(
    const Player& player,
    const std::vector<Location>& world,
    int current_location,
    std::string& status,
    Options& options,
    int width) {
        int optionNum = 1;
        options = Options{};
        options.exitsCount = world[current_location].exits.size();

        drawPlayerHeader(player, width);

        std::cout << centerString("< " + world[current_location].name + " >", width) << std::endl;
        separate(width);
        
        std::cout << world[current_location].description << std::endl;
        separate(width);

        drawStatus(status, width);

        for (int i = 0; i < world[current_location].exits.size(); i++) {
            int nextLocIndex = world[current_location].exits[i];

            std::cout << optionNum << ". Move to " << world[nextLocIndex].name << std::endl;
            optionNum++;
        }

        // Options in tavern
        if (current_location == 3) {
            options.healOption = optionNum;
            std::cout << std::to_string(options.healOption) + ". Rest & Heal (10 Gold)" << std::endl;
            optionNum++;
        }

        // Options in shop
        if (current_location == 4) {
            options.tradeOption = optionNum;
            std::cout << std::to_string(options.tradeOption) + ". Trade with shopkeeper" << std::endl;
            optionNum++;
        }

        // Inventory option
        options.invOption = optionNum;
        std::cout << std::to_string(options.invOption) + ". Open inventory" << std::endl;
        optionNum++;

        // Exit option
        std::cout << "0. Exit" << std::endl;

        separate(width, "-");
};

void openInventory(Player& player, int width) {
    std::string InvStatusString;
    int inv_choice;

    while (true) {
        drawPlayerHeader(player, width);
        drawStatus(InvStatusString, width);
                
        // Items
        for (int i = 0; i < player.inventory.size(); i++) {
            std::string item_act = "";
            if (player.inventory[i].type == ItemType::Potion) { item_act = "[Use]"; }
            if (player.inventory[i].type == ItemType::Weapon) { item_act = player.inventory[i].isEquipped ? "(Equipped)" : "[Equip]"; }

            // Item label >> cout
            std::cout << std::to_string(i + 1) + ". " + item_act + " " + player.inventory[i].name + " (x" + std::to_string(player.inventory[i].quantity) + ") - " + player.inventory[i].description;
            std::cout << std::endl;
        }

        // Empty placeholder
        if (player.inventory.empty()) {
            std::cout << "Your inventory is empty." << std::endl;
        }

        // Back option
        std::cout << "0. Back" << std::endl;

        separate(width, "-");

        // Choice
        std::cout << "Choice: ";
                
        if (!readInt(inv_choice)) {
            InvStatusString = "Incorrect choice!";
            continue;
        }

        if (inv_choice == 0) {
            // Back
            break;
        } else if (inv_choice > 0 && inv_choice <= player.inventory.size()) {
            //Item using
            InvStatusString = player.useItem(inv_choice - 1);

        } else {
            // Error
            InvStatusString = "Incorrect choice!";
        }

    }
}