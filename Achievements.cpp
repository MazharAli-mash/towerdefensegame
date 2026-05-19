#include "Achievements.h"

AchievementSystem::AchievementSystem() {
    totalRewardEarned = 0;
    buildList();
}

void AchievementSystem::buildList() {
    // Format: name, description, difficulty, gold reward, condition, target value

    // --- EASY (25g) ---
    list.push_back({"First Blood",    "Kill your first enemy",          "Easy",   25,  Condition::KILLS,           1   });
    list.push_back({"Wave Survivor",  "Survive your first wave",        "Easy",   25,  Condition::WAVES,           1   });
    list.push_back({"Shopkeeper",     "Visit the store",                "Easy",   25,  Condition::STORE_VISITED,   0   });
    list.push_back({"Lucky Find",     "Collect your first loot item",   "Easy",   25,  Condition::ITEMS_OWNED,     1   });
    list.push_back({"Builder",        "Place your first tower",         "Easy",   25,  Condition::TOWERS_PLACED,   1   });

    // --- MEDIUM (50g) ---
    list.push_back({"Goblin Slayer",  "Kill 10 enemies",                "Medium", 50,  Condition::KILLS,           10  });
    list.push_back({"Five Waves",     "Survive 5 waves",                "Medium", 50,  Condition::WAVES,           5   });
    list.push_back({"Well Funded",    "Earn 500 total gold",            "Medium", 50,  Condition::TOTAL_GOLD,      500 });
    list.push_back({"Armed",          "Equip a weapon",                 "Medium", 50,  Condition::WEAPON_EQUIPPED, 0   });
    list.push_back({"Hoarder",        "Own 5 items at once",            "Medium", 50,  Condition::ITEMS_OWNED,     5   });

    // --- HARD (100g) ---
    list.push_back({"Goblin Hunter",  "Kill 25 enemies",                "Hard",   100, Condition::KILLS,           25  });
    list.push_back({"Ten Waves",      "Survive 10 waves",               "Hard",   100, Condition::WAVES,           10  });
    list.push_back({"Wealthy",        "Earn 1000 total gold",           "Hard",   100, Condition::TOTAL_GOLD,      1000});
    list.push_back({"Fort Knox",      "Place 5 towers",                 "Hard",   100, Condition::TOWERS_PLACED,   5   });
    list.push_back({"Fully Equipped", "Fill all 5 equipment slots",     "Hard",   100, Condition::ALL_EQUIPPED,    0   });

    // --- VETERAN (200g) ---
    list.push_back({"Exterminator",   "Kill 50 enemies",                "Veteran",200, Condition::KILLS,           50  });
    list.push_back({"Unstoppable",    "Survive 20 waves",               "Veteran",200, Condition::WAVES,           20  });
    list.push_back({"Tycoon",         "Earn 2500 total gold",           "Veteran",200, Condition::TOTAL_GOLD,      2500});
}

bool AchievementSystem::meetsCondition(const Achievement& a, const GameStats& stats) {
    switch (a.condition) {
        case Condition::KILLS:           return stats.kills        >= a.target;
        case Condition::WAVES:           return stats.waves        >= a.target;
        case Condition::TOTAL_GOLD:      return stats.totalGold    >= a.target;
        case Condition::TOWERS_PLACED:   return stats.towersPlaced >= a.target;
        case Condition::ITEMS_OWNED:     return stats.itemsOwned   >= a.target;
        case Condition::LEVEL:           return stats.level        >= a.target;
        case Condition::STORE_VISITED:   return stats.storeVisited;
        case Condition::WEAPON_EQUIPPED: return stats.weaponEquipped;
        case Condition::ALL_EQUIPPED:    return stats.allEquipped;
        default:                         return false;
    }
}

int AchievementSystem::check(const GameStats& stats) {
    int goldEarned = 0;

    for (Achievement& a : list) {
        if (a.unlocked) continue;  // skip already unlocked ones

        if (meetsCondition(a, stats)) {
            a.unlocked = true;
            goldEarned += a.reward;

            std::cout << "\n*** ACHIEVEMENT UNLOCKED: " << a.name
                      << " [" << a.difficulty << "] +"
                      << a.reward << "g ***\n";
            std::cout << "    " << a.description << "\n";
        }
    }

    totalRewardEarned += goldEarned;
    return goldEarned;
}

void AchievementSystem::display() {
    std::cout << "\n--- Filter: 1=All  2=Easy  3=Medium  4=Hard  5=Veteran  6=Unlocked only ---\n";
    std::cout << "Choose filter: ";

    int filter;
    std::cin >> filter;

    std::string filterDiff  = "";
    bool unlockedOnly = (filter == 6);
    if      (filter == 2) filterDiff = "Easy";
    else if (filter == 3) filterDiff = "Medium";
    else if (filter == 4) filterDiff = "Hard";
    else if (filter == 5) filterDiff = "Veteran";

    std::cout << "\n========== ACHIEVEMENTS ==========\n";

    int shown    = 0;
    int unlocked = 0;

    for (Achievement& a : list) {
        if (a.unlocked) unlocked++;

        // Apply filters
        if (!filterDiff.empty() && a.difficulty != filterDiff) continue;
        if (unlockedOnly && !a.unlocked) continue;

        std::string status = a.unlocked ? "[X]" : "[ ]";
        std::cout << status << " [" << a.difficulty << "] "
                  << a.name << " - " << a.description
                  << "  (+" << a.reward << "g)\n";
        shown++;
    }

    if (shown == 0) std::cout << "No achievements match this filter.\n";

    std::cout << "\nProgress: " << unlocked << " / " << list.size() << " unlocked\n";
    std::cout << "Total achievement gold earned: " << totalRewardEarned << "g\n";
    std::cout << "==================================\n";

    std::cin.ignore(10000, '\n');
}
