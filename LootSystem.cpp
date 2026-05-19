#include "LootSystem.h"
#include <cstdlib>

LootSystem::LootSystem() {
    totalWeight = 0;
    buildTable();
}

void LootSystem::buildTable() {
    // Format: Item(name, type, boost, sellValue, effect description), weight
    // Higher weight = drops more often (common items have high weight)
    table = {
        { Item("Iron Sword",    "Weapon", 5,  25, "+5 tower damage"),   30 },
        { Item("Leather Boots", "Boots",  10, 20, "+10 gold per kill"), 30 },
        { Item("Iron Helmet",   "Helmet", 15, 20, "+15 max HP"),        25 },
        { Item("Chain Shirt",   "Chest",  25, 35, "+25 max HP"),        20 },
        { Item("Steel Shield",  "Shield", 5,  30, "-5 damage taken"),   20 },
        { Item("Elven Bow",     "Weapon", 10, 50, "+10 tower damage"),  10 },
        { Item("Mage Robe",     "Chest",  40, 55, "+40 max HP"),        8  },
        { Item("Dragon Helm",   "Helmet", 30, 60, "+30 max HP"),        7  },
        { Item("Golden Boots",  "Boots",  20, 60, "+20 gold per kill"), 5  },
        { Item("Excalibur",     "Weapon", 20, 100, "+20 tower damage"), 3  },
    };

    // Add up all the weights so we know the total range to roll in
    totalWeight = 0;
    for (LootEntry& e : table) totalWeight += e.weight;
}

bool LootSystem::rollLoot(Item& dropped) {
    // 40% chance: nothing drops at all
    if ((rand() % 100) < 40) return false;

    // Pick a random number in the total weight range
    int roll = rand() % totalWeight;

    // Walk through the table, adding up weights until we pass the roll
    // This gives rarer items (low weight) a smaller slice of the range
    int cumulative = 0;
    for (LootEntry& e : table) {
        cumulative += e.weight;
        if (roll < cumulative) {
            dropped = e.item;
            return true;
        }
    }

    return false;
}
