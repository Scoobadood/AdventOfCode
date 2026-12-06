#include <cassert>
#include <cstdlib>
#include <iostream>
#include <map>

#include "loader.hpp"

// First we build a map of all node connections
// Now, IFF the grid is square, then the central node is on a diagonal from one corner to another.
// We can easily find a corner node as it has only two neighbours.
// Pick one (C) , it doesn't matter which
//  C--A--
//  |  |
//  B--D1--Z--
//  |  |   |
//     Y---D2
// Given a corner, we also know it's two neighbours (A and B above).
// And given THAT data we can find the next step along the diagonal, D1
// it is one of only two nodes in the intersection of neighbours of A and B (the other is C which we know
// and can eliminate).
// Now given D1 (and A and B) we can identify Y and Z, the other two neighbours of D1 that are not A and B
// We repeat this process until we find the opposite corner (which has only two neighbours)
// At this point we have the full diagonal and the middle element is the centre most node.
// If the grid is a rectangle then we will catch it. In that case we can still get an answer
// by computing diagonals for three of the corners which will give us the width and height of the grid
// It wasnt in this case.

#define PLEASE_EXPLAIN

//  O--A--
//  |  |
//  B--X
//  |
// Given O, A and B
static int find_diagonal_element_from_neighbours(int o, int a, int b, std::map<int, std::vector<int> > connections) {
    // Find the union of the set of nodes connected to A and B, find X
    auto s1 = connections[a];
    auto s2 = connections[b];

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
static std::optional<std::pair<int, int> > find_neighbours_of_diagonal(int a, int b, int x,
                                                                       std::map<int, std::vector<int> > connections) {
    // Z and Y are the neighbours of X that are not A and B
    auto s1 = connections[x];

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


static bool find_a_corner(const std::map<int, std::vector<int> > &connection_map, int &corner_idx,
                          std::pair<int, int> &neighbours) {
    for (const auto &[from_idx, neighbour_indices]: connection_map) {
        if (neighbour_indices.size() == 2) {
            corner_idx = from_idx;
            const auto it = neighbour_indices.begin();
            neighbours = std::pair<int, int>{*it, *std::next(it)};
            return true;
        }
    }

    return false;
}


int main(int argc, const char *argv[]) {
    if (argc == 1) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    // Parse data into connection map
    const auto conns = load_connections(argv[1]);

    // Now find a diagonal path
    std::vector<int> diagonal;

    // Find a corner as the first part of the diagonal
    int diag_node_idx;
    std::pair<int, int> neighbours;
    if (!find_a_corner(conns, diag_node_idx, neighbours)) {
        std::cerr << "Weird data";
        return EXIT_FAILURE;
    }
    diagonal.push_back(diag_node_idx);

    // Now repeatedly step along the diagonal
    while (true) {
        diag_node_idx =
                find_diagonal_element_from_neighbours(diag_node_idx, neighbours.first, neighbours.second, conns);
        diagonal.push_back(diag_node_idx);

        auto maybe_neighbours = find_neighbours_of_diagonal(neighbours.first, neighbours.second, diag_node_idx, conns);
        // If no neighbours, we reached an opposite corner
        if (!maybe_neighbours.has_value()) {
            break;
        }
        // Otherwise repeat
        neighbours = *maybe_neighbours;
    }

    // Report
    std::cout << "Diagonal is : ";
    for (const auto &d: diagonal) {
        std::cout << d << " ";
    }
    std::cout << "\n Central node is " << diagonal[diagonal.size() / 2] << "\n";


    return EXIT_SUCCESS;
}
