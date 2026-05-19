#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <algorithm>

// One row in the leaderboard
struct ScoreEntry {
    std::string name;
    int score;
    int kills;
    int waves;
    int level;
    int achievements;
};

class ScoreSystem {
public:
    std::vector<ScoreEntry> leaderboard;  // up to 100 entries, sorted by score

    ScoreSystem();

    // Calculate final score using the formula
    int calculateScore(int kills, int waves, int level, int achievements);

    // Add a new entry and keep the list sorted
    void addScore(std::string name, int score, int kills,
                  int waves, int level, int achievements);

    // Load scores from scores.txt
    void loadScores();

    // Save scores to scores.txt
    void saveScores();

    // Show top 100 in the console
    void displayTop100();

    // Export the leaderboard to output.html
    void exportHTML();
};
