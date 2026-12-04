#include <fstream>
#include <iosfwd>
#include <iostream>
#include <vector>
#include "loader.hpp"

bool load_input(const std::filesystem::path &file_path,
                       std::vector<std::string> &items) {
    std::ifstream input{file_path};

    if (!input) {
        std::cerr << "Missing file " << file_path << "\n";
        return false;
    }

    std::string s;
    while (input >> s) {
        items.push_back(s);
    }

    if (items.empty()) {
        std::cerr << "No lines in " << file_path << "\n";
        return false;
    }

    return true;
}
