#include "Inventory.h"

Inventory::Inventory() {}

void Inventory::addItem(Item item) {
    bag.push_back(item);
    std::cout << "  [LOOT] " << item.name << " dropped! (" << item.effect << ")\n";
}

void Inventory::showAll() {
    // Show bag
    std::cout << "\n--- Bag (" << bag.size() << " items) ---\n";
    if (bag.empty()) {
        std::cout << "  (empty)\n";
    } else {
        for (int i = 0; i < (int)bag.size(); i++) {
            std::cout << "  " << i << ". "
                      << bag[i].name << " [" << bag[i].type << "]"
                      << "  " << bag[i].effect
                      << "  | Sell: " << bag[i].sellValue << "g\n";
        }
    }

    // Show equipped slots
    std::cout << "\n--- Equipped ---\n";
    if (equipped.empty()) {
        std::cout << "  (nothing equipped)\n";
    } else {
        for (int i = 0; i < (int)equipped.size(); i++) {
            std::cout << "  " << i << ". "
                      << equipped[i].type << ": "
                      << equipped[i].name
                      << " (" << equipped[i].effect << ")\n";
        }
    }
}

bool Inventory::equipItem(int bagIndex) {
    if (bagIndex < 0 || bagIndex >= (int)bag.size()) {
        std::cout << "Invalid item number.\n";
        return false;
    }

    Item toEquip = bag[bagIndex];

    // If something of the same type is already equipped, unequip it first
    for (int i = 0; i < (int)equipped.size(); i++) {
        if (equipped[i].type == toEquip.type) {
            bag.push_back(equipped[i]);  // send old item back to bag
            equipped.erase(equipped.begin() + i);
            break;
        }
    }

    // Remove from bag and add to equipped
    bag.erase(bag.begin() + bagIndex);
    equipped.push_back(toEquip);

    std::cout << toEquip.name << " equipped!\n";
    return true;
}

bool Inventory::unequipItem(int equippedIndex) {
    if (equippedIndex < 0 || equippedIndex >= (int)equipped.size()) {
        std::cout << "Invalid slot number.\n";
        return false;
    }

    bag.push_back(equipped[equippedIndex]);
    std::cout << equipped[equippedIndex].name << " unequipped.\n";
    equipped.erase(equipped.begin() + equippedIndex);
    return true;
}

int Inventory::sellItem(int bagIndex) {
    if (bagIndex < 0 || bagIndex >= (int)bag.size()) {
        std::cout << "Invalid item number.\n";
        return 0;
    }

    int gold = bag[bagIndex].sellValue;
    std::cout << bag[bagIndex].name << " sold for " << gold << " gold!\n";
    bag.erase(bag.begin() + bagIndex);
    return gold;
}

int Inventory::equipMenu() {
    int goldEarned = 0;

    showAll();

    if (bag.empty() && equipped.empty()) {
        std::cout << "No items yet - defeat enemies to find loot!\n";
        return 0;
    }

    int choice = -1;
    while (choice != 0) {
        std::cout << "\nInventory: 1=Equip  2=Unequip  3=Sell  0=Done: ";
        std::cin >> choice;

        if (choice == 0) break;

        int index;

        if (choice == 1) {
            if (bag.empty()) { std::cout << "Bag is empty.\n"; continue; }
            std::cout << "Enter bag item number to equip: ";
            std::cin >> index;
            equipItem(index);

        } else if (choice == 2) {
            if (equipped.empty()) { std::cout << "Nothing equipped.\n"; continue; }
            std::cout << "Enter equipped slot number to unequip: ";
            std::cin >> index;
            unequipItem(index);

        } else if (choice == 3) {
            if (bag.empty()) { std::cout << "Bag is empty.\n"; continue; }
            std::cout << "Enter bag item number to sell: ";
            std::cin >> index;
            goldEarned += sellItem(index);
        }

        showAll();
    }

    std::cin.ignore(10000, '\n');
    return goldEarned;
}

int Inventory::getBoost(std::string type) {
    int total = 0;
    for (Item& item : equipped) {
        if (item.type == type) total += item.boost;
    }
    return total;
}
