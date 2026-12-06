#include "loader.hpp"

#include <cassert>
#include <charconv>
#include <fstream>

// Split a string into a vector of string_views
// around a delimeter
static std::vector<std::string_view> split(std::string_view input, char delimiter) {
    std::vector<std::string_view> out;
    size_t from_idx = 0;
    while (true) {
        const size_t delim_pos = input.find(delimiter, from_idx);

        if (delim_pos == std::string_view::npos) {
            // Not found so the string from here is a single entity in out output
            // and tehre are no more bits to parse
            out.push_back(input.substr(from_idx));
            return out;
        }

        // Push a view of the next element
        out.push_back(input.substr(from_idx, delim_pos - from_idx));
        // Rinse and repeat
        from_idx = delim_pos + 1;
    }
}

// Convert a string_view to an int or throw.
static int to_int(std::string_view s) {
    int value;
    auto [last_pos, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec != std::errc{} || last_pos != s.data() + s.size()) {
        // not a number, trailing junk, or out of range
        throw std::runtime_error(std::format("Not a valid integer {}", s));
    }
    return value;
}



// Build a map of connections (node:int -> connected nodes : vector<int>)
// From the input specification
static std::map<int, std::vector<int> > build_connections(const std::vector<std::string> &spec) {
    std::map<int, std::vector<int> > connections;
    for (const auto &s: spec) {
        // Split on '-'
        auto initial_map = split(s, '-');
        assert(initial_map.size() == 2);

        auto from = to_int(initial_map[0]);
        auto mapees = split(initial_map[1], ',');
        for (const auto &m: mapees) {
            auto to = to_int(m);
            connections[from].emplace_back(to);
            connections[to].emplace_back(from);
        }
    }
    return connections;
}

std::map<int, std::vector<int> > load_connections(const std::filesystem::path &path) {
    std::ifstream in{path};
    if ( !in ) {
        throw std::runtime_error(std::format("Couldn't read file at {}", path.string()));
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        lines.push_back(std::move(line));
    }
    return build_connections(lines);
}
