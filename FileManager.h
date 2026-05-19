#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include "Map.h"

class FileManager {
public:
    // Save a map to a JSON file (e.g. "map_1.json")
    static void saveMap(const Map& map, const std::string& filename);

    // Load a map from a JSON file - returns true if successful
    static bool loadMap(Map& map, const std::string& filename);

    // Check which of map_1.json .. map_4.json exist and return their names
    static std::vector<std::string> listSavedMaps();
};
