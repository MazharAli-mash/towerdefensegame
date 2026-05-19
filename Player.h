#pragma once
#include <iostream>
#include <string>

class Player {
public:
    std::string name;
    int hp;       // health - if it hits 0, game over
    int maxHp;    // starting HP so we can show "hp / maxHp"
    int gold;     // currency to buy towers in the store
    int xp;       // experience points earned by killing enemies
    int level;    // increases when xp reaches the threshold

    // Set up the player with starting values
    Player(std::string playerName);

    // Show player info on screen (the HUD)
    void showHUD();

    // Lose HP when an enemy reaches the exit
    void takeDamage(int amount);

    // Gain XP after killing an enemy
    void gainXP(int amount);

    // Check if xp is enough to level up
    void checkLevelUp();

    // Returns true if the player is still alive
    bool isAlive();
};
