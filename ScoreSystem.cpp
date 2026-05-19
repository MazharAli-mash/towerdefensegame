#include "ScoreSystem.h"

ScoreSystem::ScoreSystem() {
    loadScores();  // load any existing scores when the game starts
}

// -------------------------------------------------------
// SCORING FORMULA
// -------------------------------------------------------
int ScoreSystem::calculateScore(int kills, int waves, int level, int achievements) {
    return (kills * 10) + (waves * 100) + (achievements * 50) + (level * 75);
}

// -------------------------------------------------------
// ADD A NEW SCORE ENTRY
// -------------------------------------------------------
void ScoreSystem::addScore(std::string name, int score, int kills,
                           int waves, int level, int achievements) {
    ScoreEntry entry;
    entry.name         = name;
    entry.score        = score;
    entry.kills        = kills;
    entry.waves        = waves;
    entry.level        = level;
    entry.achievements = achievements;

    leaderboard.push_back(entry);

    // Sort by score, highest first
    std::sort(leaderboard.begin(), leaderboard.end(),
        [](const ScoreEntry& a, const ScoreEntry& b) {
            return a.score > b.score;
        });

    // Keep only top 100
    if (leaderboard.size() > 100) {
        leaderboard.resize(100);
    }
}

// -------------------------------------------------------
// LOAD SCORES FROM FILE
// -------------------------------------------------------
void ScoreSystem::loadScores() {
    std::ifstream file("scores.txt");
    if (!file.is_open()) return;  // no file yet - first run

    std::string name;
    int score, kills, waves, level, achievements;

    // Each line: name,score,kills,waves,level,achievements
    while (file >> name >> score >> kills >> waves >> level >> achievements) {
        ScoreEntry e;
        e.name         = name;
        e.score        = score;
        e.kills        = kills;
        e.waves        = waves;
        e.level        = level;
        e.achievements = achievements;
        leaderboard.push_back(e);
    }

    file.close();

    // Sort after loading
    std::sort(leaderboard.begin(), leaderboard.end(),
        [](const ScoreEntry& a, const ScoreEntry& b) {
            return a.score > b.score;
        });
}

// -------------------------------------------------------
// SAVE SCORES TO FILE
// -------------------------------------------------------
void ScoreSystem::saveScores() {
    std::ofstream file("scores.txt");
    if (!file.is_open()) {
        std::cout << "Could not save scores.\n";
        return;
    }

    for (ScoreEntry& e : leaderboard) {
        file << e.name        << " "
             << e.score       << " "
             << e.kills       << " "
             << e.waves       << " "
             << e.level       << " "
             << e.achievements << "\n";
    }

    file.close();
    std::cout << "Scores saved to scores.txt\n";
}

// -------------------------------------------------------
// DISPLAY TOP 100 IN CONSOLE
// -------------------------------------------------------
void ScoreSystem::displayTop100() {
    std::cout << "\n========== TOP 100 PLAYERS ==========\n";
    std::cout << "Rank  Name            Score   Kills  Waves  Level  Achievements\n";
    std::cout << "--------------------------------------------------------------\n";

    if (leaderboard.empty()) {
        std::cout << "No scores yet. Play a game to get on the board!\n";
    }

    int limit = std::min((int)leaderboard.size(), 100);
    for (int i = 0; i < limit; i++) {
        ScoreEntry& e = leaderboard[i];

        // Pad rank to 4 chars
        std::string rank = std::to_string(i + 1) + ".";
        while (rank.size() < 5) rank += " ";

        // Pad name to 15 chars
        std::string name = e.name;
        while (name.size() < 15) name += " ";

        std::cout << rank << " " << name
                  << e.score        << "\t"
                  << e.kills        << "\t"
                  << e.waves        << "\t"
                  << e.level        << "\t"
                  << e.achievements << "\n";
    }

    std::cout << "======================================\n";
}

// -------------------------------------------------------
// EXPORT TO output.html
// -------------------------------------------------------
void ScoreSystem::exportHTML() {
    std::ofstream file("output.html");
    if (!file.is_open()) {
        std::cout << "Could not create output.html\n";
        return;
    }

    // Write the full HTML page
    file << R"(<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>Tower Defense - Leaderboard</title>
    <style>
        body {
            background-color: #1a1a2e;
            color: #e0e0e0;
            font-family: Arial, sans-serif;
            padding: 30px;
        }
        h1 {
            text-align: center;
            color: #f0c040;
            font-size: 2em;
            margin-bottom: 8px;
        }
        p.subtitle {
            text-align: center;
            color: #aaa;
            margin-bottom: 24px;
        }
        table {
            width: 80%;
            margin: 0 auto;
            border-collapse: collapse;
        }
        th {
            background-color: #16213e;
            color: #f0c040;
            padding: 12px 16px;
            text-align: center;
            border-bottom: 2px solid #f0c040;
        }
        td {
            padding: 10px 16px;
            text-align: center;
            border-bottom: 1px solid #2a2a4a;
        }
        tr:nth-child(even) td { background-color: #0f3460; }
        tr:nth-child(odd)  td { background-color: #16213e; }
        tr:hover td { background-color: #1f4068; }
        .rank-1 td { color: gold;    font-weight: bold; font-size: 1.1em; }
        .rank-2 td { color: silver;  font-weight: bold; }
        .rank-3 td { color: #cd7f32; font-weight: bold; }
        .medal  { font-size: 1.2em; }
    </style>
</head>
<body>
    <h1>&#127942; Tower Defense &mdash; Top Players</h1>
    <p class="subtitle">Score = (Kills &times; 10) + (Waves &times; 100) + (Achievements &times; 50) + (Level &times; 75)</p>
    <table>
        <thead>
            <tr>
                <th>Rank</th>
                <th>Player</th>
                <th>Score</th>
                <th>Kills</th>
                <th>Waves</th>
                <th>Level</th>
                <th>Achievements</th>
            </tr>
        </thead>
        <tbody>
)";

    int limit = std::min((int)leaderboard.size(), 100);
    for (int i = 0; i < limit; i++) {
        ScoreEntry& e = leaderboard[i];

        // Pick a CSS class and medal for top 3
        std::string rowClass = "";
        std::string medal    = std::to_string(i + 1);
        if      (i == 0) { rowClass = "rank-1"; medal = "<span class='medal'>&#127945;</span>"; }
        else if (i == 1) { rowClass = "rank-2"; medal = "<span class='medal'>&#129352;</span>"; }
        else if (i == 2) { rowClass = "rank-3"; medal = "<span class='medal'>&#129353;</span>"; }

        file << "            <tr class='" << rowClass << "'>\n"
             << "                <td>" << medal        << "</td>\n"
             << "                <td>" << e.name        << "</td>\n"
             << "                <td>" << e.score       << "</td>\n"
             << "                <td>" << e.kills       << "</td>\n"
             << "                <td>" << e.waves       << "</td>\n"
             << "                <td>" << e.level       << "</td>\n"
             << "                <td>" << e.achievements << "</td>\n"
             << "            </tr>\n";
    }

    file << R"(        </tbody>
    </table>
</body>
</html>
)";

    file.close();
    std::cout << "Leaderboard exported to output.html - open it in your browser!\n";
}
