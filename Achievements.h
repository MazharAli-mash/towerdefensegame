#pragma once
#include <vector>
#include <string>
#include <iostream>

// All the things achievements can track
enum class Condition {
    KILLS,            // total enemies killed
    WAVES,            // waves survived
    TOTAL_GOLD,       // total gold ever earned (even if spent)
    TOWERS_PLACED,    // total towers ever built
    ITEMS_OWNED,      // items currently in bag + equipped
    LEVEL,            // player level
    STORE_VISITED,    // has visited the store at least once
    WEAPON_EQUIPPED,  // has a weapon equipped
    ALL_EQUIPPED      // all 5 equipment slots are filled
};

// A snapshot of the player's progress - passed to check() each time
struct GameStats {
    int  kills          = 0;
    int  waves          = 0;
    int  totalGold      = 0;
    int  towersPlaced   = 0;
    int  itemsOwned     = 0;
    int  level          = 1;
    bool storeVisited   = false;
    bool weaponEquipped = false;
    bool allEquipped    = false;
};

struct Achievement {
    std::string name;
    std::string description;
    std::string difficulty;  // "Easy", "Medium", "Hard", "Veteran"
    int         reward;      // gold given when unlocked
    bool        unlocked;
    Condition   condition;
    int         target;      // value needed (0 for true/false conditions)

    Achievement(std::string n, std::string desc, std::string diff,
                int rew, Condition cond, int tgt)
        : name(n), description(desc), difficulty(diff),
          reward(rew), unlocked(false), condition(cond), target(tgt) {}
};

class AchievementSystem {
public:
    std::vector<Achievement> list;
    int totalRewardEarned;

    AchievementSystem();
    void buildList();

    // Check all achievements - returns gold earned from newly unlocked ones
    int check(const GameStats& stats);

    // Show the achievement board with a difficulty filter
    void display();

private:
    bool meetsCondition(const Achievement& a, const GameStats& stats);
};
