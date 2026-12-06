#include "finders.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>

//  O--A--
//  |  |
//  B--X
//  |
// Given O, A and B
int find_diagonal_element_from_neighbours(int o, int a, int b, const ConnectionMap &connections) {
    // Find the union of the set of nodes connected to A and B, find X
    auto s1 = connections.at(a);
    auto s2 = connections.at(b);

    // We want the item in both sets that is not o
    std::ranges::sort(s1);
    std::ranges::sort(s2);
    std::vector<int> out;
    std::ranges::set_intersection(s1, s2, std::back_inserter(out));
    assert(out.size() == 2);

    int ret = (out[0] != o) ? out[0] : out[1];
#ifdef PLEASE_EXPLAIN
    std::cout << "Find next diagonal element\n";
    std::cout << std::format("  Looking for common neighbour of {} and {} that isn't {}.\n", a, b, o);
    std::cout << std::format("  Choices are {} and {}. Returning {}.\n", out[0], out[1], ret);
#endif
    return ret;
}

//  O--A--
//  |  |
//  B--X--Z
//  |  |
//     Y
// Given A, B and X, find Z and Y
std::optional<std::pair<int, int> > find_neighbours_of_diagonal(int a, int b, int x,
                                                                       const ConnectionMap &connections) {
    // Z and Y are the neighbours of X that are not A and B
    auto s1 = connections.at(x);

    // If s1 only has two connecions, its a corner.
    if (s1.size() == 2) return std::nullopt;

    // If we dont have two neghbours (corner) then we must have four unless
    // the diagonal ran into a wall in which case we have three neigbours
    // and a rectangular grid.
    if (s1.size() != 4) throw std::runtime_error("Squareness constraint violated!");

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


int find_a_corner(const ConnectionMap &connection_map, std::pair<int, int> &neighbours) {
    for (const auto &[from_idx, neighbour_indices]: connection_map) {
        if (neighbour_indices.size() == 2) {
            const auto it = neighbour_indices.begin();
            neighbours = std::pair<int, int>{*it, *std::next(it)};
            return from_idx;
        }
    }

    throw std::runtime_error("There are no corners here.");
}
