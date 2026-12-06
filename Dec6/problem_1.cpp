#include <cassert>
#include <cstdlib>
#include <iostream>
#include <map>

#include "loader.hpp"
#include "finders.hpp"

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

// Uncomment for running commentary. It's verbose.
// #define PLEASE_EXPLAIN

int main(int argc, const char *argv[]) {
    if (argc == 1) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    // Parse data into connection map
    const ConnectionMap conns = load_connections(argv[1]);

    // Now find a diagonal path
    std::vector<int> diagonal;

    // Find a corner as the first part of the diagonal
    std::pair<int, int> neighbours;
    int diag_node_idx = find_a_corner(conns, neighbours);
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
