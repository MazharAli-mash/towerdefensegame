#include "FileManager.h"

// -------------------------------------------------------
// SAVE MAP TO JSON
// -------------------------------------------------------
void FileManager::saveMap(const Map& map, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not save to " << filename << "\n";
        return;
    }

    // Write JSON manually - no library needed
    file << "{\n";
    file << "  \"name\": \""     << map.config.name     << "\",\n";
    file << "  \"turnRow1\": "   << map.config.turnRow1  << ",\n";
    file << "  \"turnRow2\": "   << map.config.turnRow2  << ",\n";
    file << "  \"rows\": "       << ROWS                 << ",\n";
    file << "  \"cols\": "       << COLS                 << ",\n";
    file << "  \"grid\": [\n";

    // Write each row of the grid as a quoted string
    for (int r = 0; r < ROWS; r++) {
        file << "    \"";
        for (int c = 0; c < COLS; c++) {
            file << map.grid[r][c];
            if (c < COLS - 1) file << " ";
        }
        file << "\"";
        if (r < ROWS - 1) file << ",";
        file << "\n";
    }

    file << "  ]\n";
    file << "}\n";

    file.close();
    std::cout << "Map '" << map.config.name << "' saved to " << filename << "\n";
}

// -------------------------------------------------------
// LOAD MAP FROM JSON
// Simple search-based parser - no library needed
// -------------------------------------------------------
bool FileManager::loadMap(Map& map, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not open " << filename << "\n";
        return false;
    }

    // Read the entire file into one string
    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    file.close();

    // Helper: find "key": value and return the integer after it
    auto readInt = [&](const std::string& key) -> int {
        std::string search = "\"" + key + "\": ";
        size_t pos = content.find(search);
        if (pos == std::string::npos) return -1;
        pos += search.length();
        return std::stoi(content.substr(pos));
    };

    // Helper: find "key": "value" and return the string between the quotes
    auto readStr = [&](const std::string& key) -> std::string {
        std::string search = "\"" + key + "\": \"";
        size_t pos = content.find(search);
        if (pos == std::string::npos) return "";
        pos += search.length();
        size_t end = content.find("\"", pos);
        return content.substr(pos, end - pos);
    };

    // Read the two values we need to reconstruct the map
    map.config.name     = readStr("name");
    map.config.turnRow1 = readInt("turnRow1");
    map.config.turnRow2 = readInt("turnRow2");

    if (map.config.turnRow1 < 0 || map.config.turnRow2 < 0) {
        std::cout << "Invalid map file: " << filename << "\n";
        return false;
    }

    // Regenerate the map from the config values
    map.generate();

    std::cout << "Map '" << map.config.name << "' loaded from " << filename << "\n";
    return true;
}

// -------------------------------------------------------
// LIST SAVED MAPS
// Checks for map_1.json through map_4.json
// -------------------------------------------------------
std::vector<std::string> FileManager::listSavedMaps() {
    std::vector<std::string> found;

    for (int i = 1; i <= 4; i++) {
        std::string filename = "map_" + std::to_string(i) + ".json";
        std::ifstream f(filename);
        if (f.good()) {
            found.push_back(filename);
            f.close();
        }
    }

    return found;
}
