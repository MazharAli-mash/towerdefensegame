#include <iostream>
#include <string>
#include <vector>
#include "Game.h"
#include "FileManager.h"

// Ask the player for their name and start a game with a given map
void startGame(Map& map) {
    std::string name;
    std::cout << "Enter your name: ";
    std::cin >> name;

    Game game(name);
    game.map = map;  // use the map we prepared (random or loaded)
    game.run();
}

// Generate all 4 layouts and save them as JSON files
void generateAndSaveMaps() {
    MapConfig layouts[] = {
        {"Classic",  3, 6},
        {"Tight",    2, 5},
        {"Spread",   2, 7},
        {"Low Path", 4, 7},
    };

    std::cout << "\n--- Generating 4 map layouts ---\n";
    for (int i = 0; i < 4; i++) {
        Map m(layouts[i]);
        std::string filename = "map_" + std::to_string(i + 1) + ".json";
        FileManager::saveMap(m, filename);
        m.display();
    }
}

// Show saved maps and let player pick one to play
void loadAndPlay() {
    std::vector<std::string> saved = FileManager::listSavedMaps();

    if (saved.empty()) {
        std::cout << "No saved maps found.\n";
        std::cout << "Use option 2 from the main menu to generate maps first.\n";
        return;
    }

    std::cout << "\n--- Saved Maps ---\n";
    for (int i = 0; i < (int)saved.size(); i++) {
        std::cout << "  " << i + 1 << ". " << saved[i] << "\n";
    }

    std::cout << "Choose a map (1-" << saved.size() << "): ";
    int pick;
    std::cin >> pick;

    if (pick < 1 || pick > (int)saved.size()) {
        std::cout << "Invalid choice.\n";
        return;
    }

    Map loadedMap;
    if (!FileManager::loadMap(loadedMap, saved[pick - 1])) return;

    loadedMap.display();
    startGame(loadedMap);
}

int main() {
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n=============================\n";
        std::cout << "   === Tower Defense Game ===\n";
        std::cout << "=============================\n";
        std::cout << "  1. New Game (random map)\n";
        std::cout << "  2. Generate & save map layouts\n";
        std::cout << "  3. Load a saved map & play\n";
        std::cout << "  0. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        if (choice == 0) {
            std::cout << "Thanks for playing!\n";
            break;
        }

        if (choice == 1) {
            // Generate a random map layout and start
            Map randomMap;
            randomMap.generateRandom();
            randomMap.display();
            startGame(randomMap);

        } else if (choice == 2) {
            generateAndSaveMaps();

        } else if (choice == 3) {
            loadAndPlay();
        }
    }

    return 0;
}
