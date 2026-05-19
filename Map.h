#pragma once
#include <iostream>
#include <vector>

const int ROWS = 10;
const int COLS = 20;

const char WALL   = '#';
const char PATH   = '.';
const char START  = 'S';
const char FINISH = 'E';

struct Position {
    int row;
    int col;
};

// Defines which rows the path turns on - changing these gives a different map shape
struct MapConfig {
    std::string name;
    int turnRow1;  // row where the path turns left for the first time
    int turnRow2;  // row where the path turns right again
};

class Map {
public:
    char grid[ROWS][COLS];
    std::vector<Position> path;
    MapConfig config;          // which layout this map uses

    Map();                     // default: Classic layout
    Map(MapConfig cfg);        // build with a specific layout

    void generate();           // builds the map from config.turnRow1 and turnRow2
    void generateRandom();     // picks a random layout then calls generate()
    void display();
};
