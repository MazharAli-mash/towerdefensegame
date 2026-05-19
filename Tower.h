#pragma once
#include <iostream>
#include <string>
#include "Enemy.h"

class Tower {
public:
    std::string name;
    int row;      // which row on the grid this tower sits on
    int col;      // which column on the grid this tower sits on
    int damage;   // how much damage it deals per attack
    int cost;     // how much gold it costs to buy

    // Place a tower at a grid position
    Tower(std::string towerName, int gridRow, int gridCol, int towerDamage, int towerCost);

    // Attack an enemy. bonusDmg comes from equipped weapons.
    void attack(Enemy& target, int bonusDmg = 0);

    // Show tower info
    void showInfo();
};
