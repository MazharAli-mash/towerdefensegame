#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Map.h"
#include "Player.h"
#include "Enemy.h"
#include "Tower.h"
#include "LootSystem.h"
#include "Inventory.h"
#include "Store.h"
#include "Achievements.h"
#include "ScoreSystem.h"

class Game {
public:
    Map               map;
    Player            player;
    std::vector<Tower>  towers;
    std::vector<Enemy>  enemies;
    LootSystem        loot;
    Inventory         inventory;
    Store             store;
    AchievementSystem achievements;
    ScoreSystem       scores;
    GameStats         stats;
    int               waveNumber;

    Game(std::string playerName);

    void run();
    void showStatus();
    void betweenWaveMenu();   // replaces the old separate calls
    void placeTowerMenu();
    void spawnWave();
    void runWave();
    void towersAttack();
    void enemiesMarch();
    bool waveOver();

    // Add gold to player AND track it in stats.totalGold
    void addGold(int amount);

    // Refresh stats that depend on inventory state
    void updateStats();
};
