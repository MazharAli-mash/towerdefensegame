#pragma once
#include <vector>
#include "Item.h"

// One entry in the loot table
struct LootEntry {
    Item item;
    int weight;  // higher weight = drops more often
};

class LootSystem {
public:
    std::vector<LootEntry> table;
    int totalWeight;

    LootSystem();
    void buildTable();

    // Try to drop an item. Returns true and fills 'dropped' if something drops.
    bool rollLoot(Item& dropped);
};
