#include <fstream>
#include <iosfwd>
#include <iostream>
#include <vector>
#include "loader.hpp"

bool load_input(const std::filesystem::path &file_path, uint32_t &width, uint32_t &height,
                       std::vector<std::string> &grid) {
    std::ifstream input{file_path};

    if (!input) {
        std::cerr << "Missing file " << file_path << "\n";
        return false;
    }

    std::string s;
    while (input >> s) {
        grid.push_back(s);
    }

    if (grid.empty()) {
        std::cerr << "No lines in " << file_path << "\n";
        return false;
    }

    height = grid.size();
    width = grid[0].size();
    if (width == 0) {
        std::cerr << "Empty line in " << file_path << "\n";
        return false;
    }

    for (const auto &s: grid) {
        if (s.size() != width) {
            std::cerr << "Uneven lines in " << file_path << "\n";
            return false;
        }
    }
    return true;
}
