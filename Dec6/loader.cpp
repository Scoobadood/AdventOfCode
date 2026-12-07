#include "loader.hpp"
#include <fstream>

#include "connection_map.hpp"

ConnectionMap load_connections(const std::filesystem::path &path) {
    std::ifstream in{path};
    if ( !in ) {
        throw std::runtime_error(std::format("Couldn't read file at {}", path.string()));
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        lines.push_back(std::move(line));
    }
    return ConnectionMap{lines};
}
