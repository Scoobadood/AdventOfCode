#include "connection_map.hpp"

#include <cassert>
#include <charconv>
#include <format>


//
// Utility string manipulations
//
//
// Split a string into a vector of string_views
// around a delimiter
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


ConnectionMap::ConnectionMap(const std::vector<std::string> &spec) {
    for (const auto &s: spec) {
        // Split on '-'
        auto initial_map = split(s, '-');
        assert(initial_map.size() == 2);

        auto from = to_int(initial_map[0]);
        auto mapees = split(initial_map[1], ',');
        for (const auto &m: mapees) {
            auto to = to_int(m);
            _edges[from].emplace_back(to);
            _edges[to].emplace_back(from);
        }
    }
}


// Return the first item that has only 2 neighbours in the connection map.
// Neighbours are also returned
int ConnectionMap::FindACornerWithNeighbours(std::pair<int, int> &neighbours) const {
    for (const auto &[from_idx, neighbour_indices]: _edges) {
        if (neighbour_indices.size() == 2) {
            const auto it = neighbour_indices.begin();
            neighbours = std::pair<int, int>{*it, *std::next(it)};
            return from_idx;
        }
    }
    throw std::runtime_error("There are no corners here.");
}

int ConnectionMap::FindFourthCorner(int o, int a, int b) const {
    // Find the intersection of the sets of nodes connected to A and B
    auto s1 = _edges.at(a);
    auto s2 = _edges.at(b);
    std::ranges::sort(s1);
    std::ranges::sort(s2);
    std::vector<int> out;
    std::ranges::set_intersection(s1, s2, std::back_inserter(out));


    assert(out.size() == 2);

    // One of the two nodes here is O, the other is the one we're looking for
    int ret = (out[0] != o) ? out[0] : out[1];
#ifdef PLEASE_EXPLAIN
    std::cout << "Find next diagonal element\n";
    std::cout << std::format("  Looking for common neighbour of {} and {} that isn't {}.\n", a, b, o);
    std::cout << std::format("  Choices are {} and {}. Returning {}.\n", out[0], out[1], ret);
#endif
    return ret;
}


std::optional<std::pair<int, int> >
ConnectionMap::FindConnectionsExcludingAB(int a, int b, int x) const {
    auto s1 = _edges.at(x);

    // If s1 only has two connections, its a corner.
    if (s1.size() == 2) return std::nullopt;
    if (s1.size() != 4) throw std::runtime_error("Expected 2 or 4 neighbours");

    auto idx = 0;
    int nbrs[2];
    std::vector<int> result;
    for (const auto &item: s1) {
        if (item == a || item == b) continue;
        nbrs[idx++] = item;
    }
#ifdef PLEASE_EXPLAIN
    std::cout << std::format("Find the new neighbours of  diagonal element {} (which aren't {} or {})\n", x, a, b);
    std::cout << std::format("  They are {} and {}.\n", nbrs[0], nbrs[1]);
#endif

    return std::make_pair(nbrs[0], nbrs[1]);
}

// Return the single common neighbour of three nodes or throw if there isn't one
//     A
//     |
//  B--?
//     |
//     C
int ConnectionMap::FindCommonNeighbourOf(int a, int b, int c) const {
    auto s1 = _edges.at(a);
    auto s2 = _edges.at(b);
    std::ranges::sort(s1);
    std::ranges::sort(s2);
    std::vector<int> out1;
    std::ranges::set_intersection(s1, s2, std::back_inserter(out1));
    if (out1.empty()) {
        throw std::runtime_error(
            std::format("No common neighbour of {}, {} (and {}) when one was expected", a, b, c));
    }

    auto s3 = _edges.at(c);
    std::ranges::sort(s3);
    std::vector<int> out2;
    std::ranges::set_intersection(out1, s3, std::back_inserter(out2));

    if (out2.size() != 1) {
        throw std::runtime_error(
            std::format("Expected one common neighbour of {}, {} and {}. Found {}", a, b, c, out2.size()));
    }
    return out2[0];
}

// Return the Neighbours of a given node.
std::vector<int> ConnectionMap::NeighboursOf(int node) const {
    return _edges.at(node);
}

int ConnectionMap::FindNeighbourWithTwoExclusions(int a, int x1, int x2) const {
    auto nbrs = _edges.at(a);
    if (nbrs.size() != 3) {
        throw std::runtime_error(
            std::format("Called FindNeighbourWithTwoExclusions on a node ({}) with {} neighbours", a, nbrs.size()));
    }
    for (const auto n: nbrs) {
        if (n != x1 && n != x2) {
            return n;
        }
    }
    throw std::runtime_error("find_neighbours_with_exclusions failed.");
}

int ConnectionMap::FindNeighbourWithThreeExclusions(int a, int x1, int x2, int x3) const {
    auto nbrs = _edges.at(a);
    if (nbrs.size() != 4) {
        throw std::runtime_error(
            std::format("Called FindNeighbourWithThreeExclusions on a node ({}) with {} neighbours", a, nbrs.size()));
    }
    for (const auto n: nbrs) {
        if (n != x1 && n != x2 && n != x3) {
            return n;
        }
    }
    throw std::runtime_error("find_neighbours_with_exclusions failed.");
}
