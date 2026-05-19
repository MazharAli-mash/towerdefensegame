#include "Map.h"
#include <cstdlib>

// Default constructor - uses the Classic layout
Map::Map() {
    config = {"Classic", 3, 6};
    generate();
}

// Constructor with a specific layout
Map::Map(MapConfig cfg) {
    config = cfg;
    generate();
}

// Pick a random layout and generate it
void Map::generateRandom() {
    MapConfig options[] = {
        {"Classic",  3, 6},
        {"Tight",    2, 5},
        {"Spread",   2, 7},
        {"Low Path", 4, 7},
    };
    int pick  = rand() % 4;
    config    = options[pick];
    generate();
}

// Build the snake path using config.turnRow1 and config.turnRow2
// Changing these two row numbers produces a completely different map
void Map::generate() {
    int r1 = config.turnRow1;
    int r2 = config.turnRow2;

    // Step 1: fill every cell with a wall
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            grid[r][c] = WALL;

    path.clear();

    // Helper: mark a cell as PATH and record it in the path list
    auto addStep = [&](int r, int c) {
        grid[r][c] = PATH;
        path.push_back({r, c});
    };

    // Carve the snake in walking order (S → E)
    for (int c = 0; c < COLS; c++)       addStep(0,  c);         // row 0 → right
    for (int r = 1; r <= r1; r++)        addStep(r,  COLS - 1);  // col 19 ↓ to r1
    for (int c = COLS - 2; c >= 0; c--) addStep(r1, c);          // row r1 ← left
    for (int r = r1 + 1; r <= r2; r++)  addStep(r,  0);          // col 0  ↓ to r2
    for (int c = 1; c < COLS; c++)       addStep(r2, c);          // row r2 → right
    for (int r = r2 + 1; r < ROWS; r++) addStep(r,  COLS - 1);   // col 19 ↓ to end

    // Mark start and end
    grid[0][0]              = START;
    grid[ROWS - 1][COLS - 1] = FINISH;
}

void Map::display() {
    std::cout << "\n=== MAP: " << config.name << " ===\n\n";
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++)
            std::cout << grid[r][c] << " ";
        std::cout << "\n";
    }
    std::cout << "\nLegend:  S=Spawn  E=Exit  .=Path  #=Place towers  T=Tower\n\n";
}
