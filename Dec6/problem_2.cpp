#include <cassert>
#include <cstdlib>
#include <iostream>
#include "grid.hpp"
#include "loader.hpp"

// So from part 1 we know how to find a diagonal of the grid
// We also know that the grid is 41x41
// We need to place three lights at
// The light with ID 1 goes at coordinates 47,30.
// The light with ID 2 goes at coordinates 29,59.
// The light with ID 3 goes at coordinates 56,35.
// Incidentally tells us that the top left is not at 0,0
//
// Now having a diagonal doesn't tell us which one so we effectively have the following orientations
// TL -> BR, BR -> TL, BL -> TR, TR -> BL
// We also have two possible grids for each orientation since we can always
// "flip" the grid around the diagonal
//

// We could fill out the rest of the grid recursively then flip and rotate it until we meet the three criteria
// How?
// Allocate 41x41  and populate the diagonal, assume it's top left to bottom right
// Now fill by rows and columns
//
// +---+---+---+---+---
// | A | F | 1 |   |
// +---+---+---+---+---
// | G | B | 2 |   |
// +---+---+---+---+---
// |   |   | C |   |
// +---+---+---+---+---
// |   |   |   | D |
// +---+---+---+---+---
// |   |   |   |   | E
//
//
// We can compute 1 as the third neighbour of F (not A or B)
// We can compute 2 as the shared neighbour of 1, B and C
// Now we have
// +---+---+---+---+---
// | A | F | H | 1 |
// +---+---+---+---+---
// | G | B | I | 2 |
// +---+---+---+---+---
// |   |   | C | 3 |
// +---+---+---+---+---
// |   |   |   | D |
// +---+---+---+---+---
// |   |   |   |   | E
//
// We can compute 1 as the third neighbour of H (not F or I)
// We can compute 2 as the neighbour of I that is not H, B or C
// We can compute 3 as the shared neighbour of 2, C and D
// This pattern repeats; first and last rows are handled specially, (1 and 3) middle rows are 2


//
// Given two sets of points that are in correspondence
// and are related by a transformation including
// horizontal, vertical and diagonal flips as well as a global translation,
// compute which of those flips are required to map one
// to the other.
void transform_solver(const std::array<Vec2i, 3> &constraint_triangle,
                      const std::array<Vec2i, 3> &source_triangle,
                      bool &flipHorizontal,
                      bool &flipVertical,
                      bool &flipDiagonal) {
    // Compute edges P1P2 and P1P3 for both triangles
    // This removes the global transform.

    Vec2i target_edge1 = constraint_triangle[1] - constraint_triangle[0];
    Vec2i target_edge2 = constraint_triangle[2] - constraint_triangle[0];
    Vec2i source_edge1 = source_triangle[1] - source_triangle[0];
    Vec2i source_edge2 = source_triangle[2] - source_triangle[0];

    // Arrange source and target vectors into columns of 2x2 matrices Source and Target
    // Compute M, the matrix which maps source to target 
    // M Source = Target
    // => M = Target.Source_inv
    // Compute Source_inv
    // Source_inv = 1/det | s2.y -s2.x|
    //                    |-s1.y  s1.x|
    auto m00 = target_edge1.x * source_edge2.y - target_edge2.x * source_edge1.y;
    auto m10 = -target_edge1.x * source_edge2.x + target_edge2.x * source_edge1.x;
    auto m01 = target_edge1.y * source_edge2.y - target_edge2.y * source_edge1.y;
    auto m11 = -target_edge1.y * source_edge2.x + target_edge2.y * source_edge1.x;
    // We care about the sig of the det but not its value.
    int det = source_edge1.x * source_edge2.y - source_edge2.x * source_edge1.y;
    if (det < 0) { m00 = -m00; m01 = -m01; m10 = -m10; m11 = -m11; }

    // A horizontal flip maps X to -X, a vertical flip maps Y to -Y and a diagonal flip swaps X and Y so we have
    // H = | -1 0 |    V = | 1  0 |    D = | 0 1 |
    //     |  0 1 |        | 0 -1 |        | 1 0 |
    // H and V only affect the leading diagonal so if there is no diagonal flip,
    // then t10 == t01 == 0
    flipDiagonal = (m10 != 0 || m01 != 0);

    // Without a diagonal flip, a horizontal flip is present if m00 < 0
    // and a vertical flip if m11 < 0
    // With a diagonal flip, these values move to m10 and m01 resp.
    bool hasHorizontalFlip = false, hasVerticalFlip = false;
    if (flipDiagonal) {
        flipHorizontal = (m10 < 0);
        flipVertical = (m01 < 0);
    } else {
        flipHorizontal = (m00 < 0);
        flipVertical = (m11 < 0);
    }
}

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
    int diag_node_idx = conns.FindACornerWithNeighbours(neighbours);
    diagonal.push_back(diag_node_idx);

    // Now repeatedly step along the diagonal
    while (true) {
        diag_node_idx = conns.FindFourthCorner(diag_node_idx, neighbours.first, neighbours.second);
        diagonal.push_back(diag_node_idx);

        auto maybe_neighbours = conns.FindConnectionsExcludingAB(neighbours.first, neighbours.second, diag_node_idx);

        // If no neighbours, we reached an opposite corner
        if (!maybe_neighbours.has_value()) {
            break;
        }
        // Otherwise repeat
        neighbours = *maybe_neighbours;
    }

    // We have the diagonal. set up my grid to find all entries
    auto sz = diagonal.size();
    Grid grid(sz);

    // Fill diagonal
    for (auto i = 0; i < sz; ++i) {
        grid.set(i, i, diagonal[i]);
    }


    // Populate neighbours of top left corner arbitrarily
    const auto &corner_neighbours = conns.NeighboursOf(diagonal[0]);
    grid.set(1, 0, corner_neighbours[0]);
    grid.set(0, 1, corner_neighbours[1]);

    // Fill out upper right
    for (auto col = 2; col < sz; col++) {
        auto src = grid.at(col - 1, 0);
        auto x1 = grid.at(col - 2, 0);
        auto x2 = grid.at(col - 1, 1);
        auto v = conns.FindNeighbourWithTwoExclusions(src, x1, x2);
        grid.set(col, 0, v);

        for (size_t row = 1; row < col - 1; ++row) {
            src = grid.at(col - 1, row);
            x1 = grid.at(col - 2, row);
            x2 = grid.at(col - 1, row - 1);
            auto x3 = grid.at(col - 1, row + 1);
            v = conns.FindNeighbourWithThreeExclusions(src, x1, x2, x3);
            grid.set(col, row, v);
        }

        auto above = grid.at(col, col - 2);
        auto left = grid.at(col - 1, col - 1);
        auto below = grid.at(col, col);
        v = conns.FindCommonNeighbourOf(above, left, below);
        grid.set(col, col - 1, v);
    }

    // Do lower left triangle symmetrically
    for (auto row = 2; row < sz; row++) {
        auto src = grid.at(0, row - 1);
        auto x1 = grid.at(0, row - 2);
        auto x2 = grid.at(1, row - 1);
        auto v = conns.FindNeighbourWithTwoExclusions(src, x1, x2);
        grid.set(0, row, v);

        for (size_t col = 1; col < row - 1; ++col) {
            src = grid.at(col, row - 1);
            x1 = grid.at(col, row - 2);
            x2 = grid.at(col - 1, row - 1);
            auto x3 = grid.at(col + 1, row - 1);
            v = conns.FindNeighbourWithThreeExclusions(src, x1, x2, x3);
            grid.set(col, row, v);
        }

        // Filling out col = row-1, row = row
        auto left = grid.at(row - 2, row);
        auto right = grid.at(row, row);
        auto above = grid.at(row - 1, row - 1);
        v = conns.FindCommonNeighbourOf(above, left, right);
        grid.set(row - 1, row, v);
    }

    // The light with ID 1 goes at coordinates 47,30.
    // The light with ID 2 goes at coordinates 29,59.
    // The light with ID 3 goes at coordinates 56,35.
    const std::array<Vec2i, 3> constraints{
        Vec2i{47, 30},
        Vec2i{29, 59},
        Vec2i{56,35}
    };

    const std::array<Vec2i, 3> given{
        grid.coordinateOf(1),
        grid.coordinateOf(2),
        grid.coordinateOf(3)
    };

    bool h, v, d;
    transform_solver(constraints, given, h, v, d);
    // ID 7 would end up at coordinates 12,22.

    if (v) grid.flipVertically();
    if (h) grid.flipHorizontally();
    if (d) grid.flipDiagonally();

    // Grid is now correctly oriented but we still need to compute the translation of (0,0)

    auto my_point = grid.coordinateOf(1);
    Vec2i transform = constraints[0] - my_point;
    // Sanity check
    my_point = grid.coordinateOf(2) + transform;
    assert(my_point.x == constraints[1].x && my_point.y == constraints[1].y);
    my_point = grid.coordinateOf(3) + transform;
    assert(my_point.x == constraints[2].x && my_point.y == constraints[2].y);


    auto desired_point = grid.coordinateOf(2026) + transform;
    std::cout << desired_point.x << ", " << desired_point.y << "\n";

    return EXIT_SUCCESS;
}
