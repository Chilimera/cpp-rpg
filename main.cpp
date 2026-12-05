#include <iostream>
#include <vector>
#include <string>
#include "utils/utils.h"
#include "types.h"
#include "ui/ui.h"
#include "utils/storage.h"

int main() {
    // Terminal setting
    Size windowSize {70, 25};
    std::string SetWindowSizeCmd = "mode con: cols=" + std::to_string(windowSize.x) + " lines=" + std::to_string(windowSize.y);

    std::system(SetWindowSizeCmd.c_str());
    std::system("chcp 65001 > nul");
    std::system("title RPG[test]");

    // Creating world
    std::vector<Location> world {
        Location{"Village", "A small but lively village with wooden houses and a bustling market square. The air smells of fresh bread and hay. Locals are chatting near the well, and a path leads north to the dark Forest.", {1, 3, 4}},
        Location{"Forest", "A dense, shadowy forest where sunlight barely reaches the ground. Twisted roots trip the unwary, and the rustling in the bushes hints at hidden creatures. A narrow trail winds deeper into the woods, while another leads back to the Village.", {0, 2}},
        Location{"Cave", "A cold, damp cave entrance yawns in the rocky cliff. The sound of dripping water echoes in the darkness, and faint scratching noises come from the depths. It's clearly dangerous, but rumors say there's treasure inside.", {1}},
        Location{"Tavern", "A cozy tavern with a crackling fireplace and the smell of roasted meat. The wooden tables are full of travelers swapping stories. You can rest here to recover HP, or listen to the bard for hints about hidden places.", {0}},
        Location{"Shop", "A quaint shop with shelves lined with potions, tools, and odd trinkets. The shopkeeper watches you shrewdly from behind the counter, ready to buy your loot or sell you something useful for the road.", {0}}
    };

    // Main varibles
    std::string StatusString;
    Options options;

    int currentlocation = 0;
    int choice;

    // ---------- Game loading ----------

    // Creating the hero
    Player player {"Hero", 70, 100, 20};

    // Item db loading
    ItemDB itemDB = loadItems("data/items.tbl");

    // Loading save
    bool isLoaded = loadGame("data/save.sav", player, currentlocation, itemDB);

    // Start screen if not loaded savefile
    if (!isLoaded) {
        // Clearing screen
        clearScreen();

        // Loading default savefile
        loadGame("data/defsave.sav", player, currentlocation, itemDB);

        // Requesting name
        std::cout << "Player name > ";
        std::getline(std::cin, player.name);
    
        if (player.name.empty()) {
            player.name = "Hero";
        }
    }

    // ----------- Main cycle ----------
    while (true) {
        drawLocationScreen(player, world, currentlocation, StatusString, options, windowSize.x);

        std::cout << "Choice: ";

        if (!readInt(choice)) {
            StatusString = "Incorrect choice!";
            continue;
        }

        // ---------- Logic ----------

        switch (options.resolve(choice)){
            case Action::Exit:
                saveGame("data/save.sav", player, currentlocation);
                return 0;

            case Action::Move:
                currentlocation = world[currentlocation].exits[choice - 1];
                break;

            case Action::Heal:
                // Player.heal() in future!!
                if (player.hp >= player.max_hp) {
                    StatusString = "You're already on max hp!";

                } else if (player.spendGold(10)) {
                    player.heal(player.max_hp);
                    StatusString = "You rested and recovered full hp!";

                } else {
                    StatusString = "Not enough gold!";
                }

                break;
            
            case Action::Inventory:
                openInventory(player, windowSize.x);
                break;
            
            case Action::Trade:
                StatusString = "Not realized yet.";
                break;
            
            case Action::Invalid:
                StatusString = "Incorrect choice!";
                break;
        }
    }
}