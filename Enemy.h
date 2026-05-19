#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Map.h"

class Enemy {
public:
    std::string name;
    int hp;           // current health
    int maxHp;        // starting health
    int damage;       // damage dealt to player if it reaches the exit
    int reward;       // gold the player earns for killing this enemy
    int xpReward;     // XP the player earns for killing this enemy
    int pathIndex;    // which step on the path the enemy is currently on
    bool alive;

    // Create an enemy with a given name and stats
    Enemy(std::string enemyName, int enemyHp, int enemyDamage, int goldReward, int xpGiven);

    // Move one step forward on the path
    // Returns true if the enemy reached the exit
    bool move(const std::vector<Position>& path);

    // Take damage from a tower
    void takeDamage(int amount);

    // Show enemy info
    void showInfo();
};
