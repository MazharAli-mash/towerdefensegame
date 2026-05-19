#include "Game.h"

Game::Game(std::string playerName) : player(playerName) {
    waveNumber = 1;
    srand((unsigned int)time(0));
}

// Add gold to player and track the total for achievements
void Game::addGold(int amount) {
    player.gold   += amount;
    stats.totalGold += amount;
}

// Refresh the stats fields that depend on inventory state
void Game::updateStats() {
    stats.itemsOwned = (int)inventory.bag.size() + (int)inventory.equipped.size();
    stats.level      = player.level;

    // Check weapon equipped and all-slots-filled
    stats.weaponEquipped = false;
    std::vector<std::string> slotTypes = {"Weapon","Helmet","Chest","Boots","Shield"};
    int filledSlots = 0;

    for (std::string& slot : slotTypes) {
        for (Item& item : inventory.equipped) {
            if (item.type == slot) {
                filledSlots++;
                if (slot == "Weapon") stats.weaponEquipped = true;
            }
        }
    }
    stats.allEquipped = (filledSlots == 5);
}

// -------------------------------------------------------
// MAIN LOOP
// -------------------------------------------------------
void Game::run() {
    std::cout << "\nWelcome, " << player.name << "!\n";
    std::cout << "Place towers on # cells to stop enemies reaching E.\n";

    while (player.isAlive()) {
        showStatus();
        betweenWaveMenu();
        spawnWave();
        runWave();

        if (!player.isAlive()) break;

        // Wave cleared
        stats.waves++;
        addGold(30);  // bonus gold tracked automatically
        std::cout << "\n*** Wave " << waveNumber << " cleared! +30 bonus gold ***\n";

        // Check achievements after the wave
        int achieved = achievements.check(stats);
        if (achieved > 0) addGold(achieved);

        waveNumber++;

        std::cout << "Press Enter for next wave...";
        std::cin.get();
    }

    std::cout << "\n========== GAME OVER ==========\n";
    std::cout << "You survived " << waveNumber - 1 << " wave(s).\n";
    player.showHUD();

    // Count unlocked achievements
    int unlockedCount = 0;
    for (Achievement& a : achievements.list) {
        if (a.unlocked) unlockedCount++;
    }

    // Calculate final score
    int finalScore = scores.calculateScore(
        stats.kills, stats.waves, player.level, unlockedCount);

    std::cout << "\n--- Final Score ---\n";
    std::cout << "Kills:        " << stats.kills       << " x 10 = " << stats.kills * 10       << "\n";
    std::cout << "Waves:        " << stats.waves       << " x 100 = " << stats.waves * 100     << "\n";
    std::cout << "Achievements: " << unlockedCount     << " x 50 = " << unlockedCount * 50     << "\n";
    std::cout << "Level:        " << player.level      << " x 75 = " << player.level * 75      << "\n";
    std::cout << "TOTAL SCORE:  " << finalScore << "\n\n";

    // Save to leaderboard
    scores.addScore(player.name, finalScore,
                    stats.kills, stats.waves, player.level, unlockedCount);
    scores.saveScores();
    scores.displayTop100();

    // Export HTML
    std::cout << "\nExport leaderboard to output.html? (1=Yes / 0=No): ";
    int choice;
    std::cin >> choice;
    if (choice == 1) scores.exportHTML();
}

// -------------------------------------------------------
// SHOW MAP + HUD
// -------------------------------------------------------
void Game::showStatus() {
    for (Tower& t : towers)        map.grid[t.row][t.col] = 'T';
    map.display();
    for (Tower& t : towers)        map.grid[t.row][t.col] = WALL;
    player.showHUD();
}

// -------------------------------------------------------
// BETWEEN-WAVE MENU
// -------------------------------------------------------
void Game::betweenWaveMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n--- Wave " << waveNumber << " Menu ---\n";
        std::cout << "  1. Inventory   2. Store   3. Achievements   4. Place Towers   5. Leaderboard\n";
        std::cout << "  0. Start wave\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            int soldGold = inventory.equipMenu();
            addGold(soldGold);
            updateStats();
        } else if (choice == 2) {
            stats.storeVisited = true;
            store.storeMenu(player, inventory);
            updateStats();
        } else if (choice == 3) {
            achievements.display();
        } else if (choice == 4) {
            placeTowerMenu();
        } else if (choice == 5) {
            scores.displayTop100();
        }

        // Check achievements after every menu action
        updateStats();
        int achieved = achievements.check(stats);
        if (achieved > 0) {
            addGold(achieved);
            std::cout << "Achievement gold added to your wallet!\n";
        }
    }

    std::cin.ignore(10000, '\n');
}

// -------------------------------------------------------
// TOWER PLACEMENT
// -------------------------------------------------------
void Game::placeTowerMenu() {
    std::cout << "\n--- Place Towers ---\n";
    std::cout << "  1. Archer Tower  -  15 damage  -  50 gold\n";
    std::cout << "  2. Cannon Tower  -  30 damage  -  100 gold\n";
    std::cout << "  0. Done\n\n";

    int choice = -1;
    while (choice != 0) {
        std::cout << "Gold: " << player.gold << "  Enter choice (0/1/2): ";
        std::cin >> choice;

        if (choice == 0) break;
        if (choice != 1 && choice != 2) {
            std::cout << "Please enter 0, 1, or 2.\n";
            continue;
        }

        int cost      = (choice == 1) ? 50  : 100;
        int dmg       = (choice == 1) ? 15  : 30;
        std::string n = (choice == 1) ? "Archer" : "Cannon";

        if (player.gold < cost) {
            std::cout << "Not enough gold!\n";
            continue;
        }

        int r, c;
        std::cout << "Enter row (0-" << ROWS-1 << ") and col (0-" << COLS-1 << "): ";
        std::cin >> r >> c;

        if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
            std::cout << "Out of bounds.\n"; continue;
        }
        if (map.grid[r][c] != WALL) {
            std::cout << "Can only place towers on # cells.\n"; continue;
        }

        towers.push_back(Tower(n, r, c, dmg, cost));
        player.gold -= cost;
        stats.towersPlaced++;
        std::cout << n << " Tower placed at (" << r << ", " << c << ")!\n";
    }
}

// -------------------------------------------------------
// SPAWN ENEMIES
// -------------------------------------------------------
void Game::spawnWave() {
    enemies.clear();
    int count = waveNumber + 2;
    int hp    = 30 + waveNumber * 20;

    std::cout << "\n--- Wave " << waveNumber << " ---  "
              << count << " enemies  (HP: " << hp << " each)\n\n";

    for (int i = 0; i < count; i++) {
        Enemy e("Goblin " + std::to_string(i + 1), hp, 10, 20, 30);
        e.pathIndex = -(i * 5);
        enemies.push_back(e);
    }
}

// -------------------------------------------------------
// RUN ONE FULL WAVE
// -------------------------------------------------------
void Game::runWave() {
    int round = 1;
    while (!waveOver() && player.isAlive()) {
        std::cout << "-- Round " << round << " --\n";
        towersAttack();
        enemiesMarch();

        for (Enemy& e : enemies) {
            if (e.alive && e.pathIndex >= 0) {
                std::cout << "  " << e.name
                          << ": step " << e.pathIndex
                          << "/" << (int)map.path.size() - 1 << "\n";
            }
        }
        round++;
    }
}

// -------------------------------------------------------
// TOWERS ATTACK
// -------------------------------------------------------
void Game::towersAttack() {
    for (Tower& t : towers) {
        // Find the furthest alive enemy on the path
        int bestIndex = -1;
        int bestStep  = -1;
        for (int i = 0; i < (int)enemies.size(); i++) {
            if (!enemies[i].alive)        continue;
            if (enemies[i].pathIndex < 0) continue;
            if (enemies[i].pathIndex > bestStep) {
                bestStep  = enemies[i].pathIndex;
                bestIndex = i;
            }
        }
        if (bestIndex == -1) continue;

        int weaponBoost = inventory.getBoost("Weapon");
        t.attack(enemies[bestIndex], weaponBoost);

        if (!enemies[bestIndex].alive) {
            int earned = enemies[bestIndex].reward + inventory.getBoost("Boots");
            addGold(earned);
            player.gainXP(enemies[bestIndex].xpReward);
            stats.kills++;
            std::cout << "  >> Earned " << earned << "g!\n";

            // Roll for loot drop
            Item dropped;
            if (loot.rollLoot(dropped)) {
                inventory.addItem(dropped);
                stats.itemsOwned++;
            }

            // Check achievements immediately after a kill
            int achieved = achievements.check(stats);
            if (achieved > 0) addGold(achieved);
        }
    }
}

// -------------------------------------------------------
// ENEMIES MARCH
// -------------------------------------------------------
void Game::enemiesMarch() {
    for (Enemy& e : enemies) {
        if (!e.alive) continue;
        e.pathIndex += 3;
        if (e.pathIndex >= (int)map.path.size()) {
            e.alive = false;
            player.takeDamage(e.damage);
            std::cout << "  !! " << e.name << " reached the exit!\n";
        }
    }
}

// -------------------------------------------------------
// WAVE OVER CHECK
// -------------------------------------------------------
bool Game::waveOver() {
    for (Enemy& e : enemies) {
        if (e.alive) return false;
    }
    return true;
}
