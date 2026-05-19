#include "Store.h"

Store::Store() {
    buildStock();
}

// Fill the store with a fixed set of items the player can always buy
void Store::buildStock() {
    stock = {
        Item("Iron Sword",    "Weapon", 5,  25, "+5 tower damage"),
        Item("Steel Sword",   "Weapon", 10, 50, "+10 tower damage"),
        Item("Elven Bow",     "Weapon", 15, 75, "+15 tower damage"),
        Item("Iron Helmet",   "Helmet", 15, 20, "+15 max HP"),
        Item("Dragon Helm",   "Helmet", 30, 50, "+30 max HP"),
        Item("Chain Shirt",   "Chest",  25, 30, "+25 max HP"),
        Item("Mage Robe",     "Chest",  40, 55, "+40 max HP"),
        Item("Leather Boots", "Boots",  10, 20, "+10 gold per kill"),
        Item("Golden Boots",  "Boots",  20, 50, "+20 gold per kill"),
        Item("Steel Shield",  "Shield", 5,  30, "-5 damage taken"),
        Item("Health Potion", "Potion", 30, 0,  "Restores 30 HP now"),
    };

    // Buy prices are higher than sell prices (store makes a profit)
    // We store buy price separately by using sellValue * 2 as a rule,
    // but Health Potion is special so we hardcode buy prices below
}

// Show everything in the store with buy prices
void Store::showStock(int playerGold) {
    std::cout << "\n--- Store: Buy ---  (Your gold: " << playerGold << ")\n";

    // Buy price = sellValue * 2  (except Health Potion which costs 30g)
    for (int i = 0; i < (int)stock.size(); i++) {
        int buyPrice = (stock[i].type == "Potion") ? 30 : stock[i].sellValue * 2;
        std::string affordable = (playerGold >= buyPrice) ? "" : " [not enough gold]";

        std::cout << "  " << i << ". "
                  << stock[i].name << " [" << stock[i].type << "]"
                  << "  " << stock[i].effect
                  << "  | Buy: " << buyPrice << "g"
                  << affordable << "\n";
    }
}

// Show items from the player's bag that they can sell
void Store::showSellable(Inventory& inventory) {
    std::cout << "\n--- Store: Sell (from your bag) ---\n";
    if (inventory.bag.empty()) {
        std::cout << "  (your bag is empty)\n";
        return;
    }
    for (int i = 0; i < (int)inventory.bag.size(); i++) {
        std::cout << "  " << i << ". "
                  << inventory.bag[i].name
                  << " [" << inventory.bag[i].type << "]"
                  << "  | Sell: " << inventory.bag[i].sellValue << "g\n";
    }
}

// Handle buying one item from the store
void Store::buyItem(int index, Player& player, Inventory& inventory) {
    if (index < 0 || index >= (int)stock.size()) {
        std::cout << "Invalid choice.\n";
        return;
    }

    Item& chosen = stock[index];
    int buyPrice = (chosen.type == "Potion") ? 30 : chosen.sellValue * 2;

    if (player.gold < buyPrice) {
        std::cout << "Not enough gold! Need " << buyPrice << "g, you have " << player.gold << "g.\n";
        return;
    }

    player.gold -= buyPrice;

    // Health Potion is a consumable — it works immediately and doesn't go in the bag
    if (chosen.type == "Potion") {
        player.hp += chosen.boost;
        if (player.hp > player.maxHp) player.hp = player.maxHp;
        std::cout << "You used a Health Potion! HP restored to " << player.hp << ".\n";
    } else {
        inventory.bag.push_back(chosen);
        std::cout << chosen.name << " bought and added to your bag!\n";
    }
}

// Handle selling one item from the player's bag
void Store::sellItem(int index, Player& player, Inventory& inventory) {
    if (index < 0 || index >= (int)inventory.bag.size()) {
        std::cout << "Invalid choice.\n";
        return;
    }

    int gold = inventory.bag[index].sellValue;
    std::cout << inventory.bag[index].name << " sold for " << gold << "g!\n";
    inventory.bag.erase(inventory.bag.begin() + index);
    player.gold += gold;
}

// The main store menu — player picks buy or sell until they leave
void Store::storeMenu(Player& player, Inventory& inventory) {
    std::cout << "\n========== STORE ==========\n";

    int choice = -1;
    while (choice != 0) {
        std::cout << "\nGold: " << player.gold
                  << "  |  1=Buy  2=Sell  0=Leave store: ";
        std::cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            showStock(player.gold);
            std::cout << "Enter item number to buy: ";
            int index;
            std::cin >> index;
            buyItem(index, player, inventory);

        } else if (choice == 2) {
            showSellable(inventory);
            if (!inventory.bag.empty()) {
                std::cout << "Enter item number to sell: ";
                int index;
                std::cin >> index;
                sellItem(index, player, inventory);
            }

        } else {
            std::cout << "Please enter 0, 1, or 2.\n";
        }
    }

    std::cout << "===========================\n";
    std::cin.ignore(10000, '\n');
}
