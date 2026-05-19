#pragma once
#include <vector>
#include <string>
#include <iostream>
#include "Item.h"

class Inventory {
public:
    std::vector<Item> bag;       // items the player is carrying (not equipped)
    std::vector<Item> equipped;  // currently equipped (one per type max)

    Inventory();

    // Add a new item to the bag and print a message
    void addItem(Item item);

    // Show bag contents and equipped slots
    void showAll();

    // Move an item from bag into the equipped slot for its type
    bool equipItem(int bagIndex);

    // Move an equipped item back into the bag
    bool unequipItem(int equippedIndex);

    // Remove an item from the bag and return its sell value
    int sellItem(int bagIndex);

    // The full equip/unequip/sell menu shown between waves
    // Returns total gold earned from selling
    int equipMenu();

    // Total boost from all equipped items of a given type
    // e.g. getBoost("Weapon") returns sum of weapon boosts
    int getBoost(std::string type);
};
