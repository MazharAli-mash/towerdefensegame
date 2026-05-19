#pragma once
#include <string>

// One item in the game world
struct Item {
    std::string name;
    std::string type;    // "Weapon", "Helmet", "Chest", "Boots", "Shield"
    int boost;           // the number this item adds to a stat
    int sellValue;       // gold you earn by selling it
    std::string effect;  // short readable description of the boost

    // Default constructor (needed when we declare Item variables without values)
    Item() : boost(0), sellValue(0) {}

    // Constructor when we know all the values
    Item(std::string n, std::string t, int b, int sv, std::string eff)
        : name(n), type(t), boost(b), sellValue(sv), effect(eff) {}
};
