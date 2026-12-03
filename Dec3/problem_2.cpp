//
// OK So now we have rotations.
// We can actually ignore any question of angles because we don't need to know these and we can
// simply use x,y offset.
//
// We need to consider each pair of hashes and consider if they form one arm of a square.
//
// Given x1,y1 (first hash) and x2,y2(second hash) then we have a tentative side as (x2-x1, y2-y1)
// Let A = x2-x1 and B = y2-y1
// the next point clockwise would be
// (x3,y3) = (x2,y2) + (-B,A) then
// (x4,y4) = (x3,y3) + (-A, B)
// If all these points have a '#' then this constitutes a square
//
// Now as to finding the first two points, we'd pick the first '#' and then compare to every other '#'
//
// This suggests that we ought to preprocess the grid to store hash locations in a vector
// However, if we stpre the coord sin a set, we can get faster lookup for putative square corners
//
// So algorithm is:
// num_squares = 0
// std::unordered_set<(int,int)> hash_coords
// std::vector<(int,int)> hash_coord_vec(hash_coords.begin(),hash_coords.end());
// for first_idx = 0; first_idx < hash_coords_vec.size;
//   for second_idx = 0; second_idx < hash_coords_vec.size
//     (A,B) = hash_coords[second_idx] -hash_coords[first_idx]
//        if hash_coords.contains( (x1,y1) + (A-B,A+B) &&
//           hash_coords.contains( (x1,y1) + (-B,A)
//              num_squares++
//
// The problem here is that we can count squares more than once. To avoid this
// We can mitigate this by storing a set of points that we have already exhaustively analysed
// this way, if that point turns up again in a putative square we can abandon it.


#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <unordered_set>
#include "loader.hpp"

int main(int argc, const char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <data file>\n";
        return EXIT_FAILURE;
    }

    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<std::string> grid;

    if (!load_input(argv[1], width, height, grid)) {
        return EXIT_FAILURE;
    }

    struct Coord {
        int32_t x;
        int32_t y;

        bool operator==(const Coord &) const = default;
    };

    // Hasher for a pair of ints
    struct CoordHasher {
        uint64_t operator()(const Coord &p) const {
            std::uint64_t combined = (static_cast<std::uint64_t>(p.x) << 32) | p.y;
            return std::hash<std::uint64_t>{}(combined);
        };
    };

    // Preprocess hash coords into map
    std::unordered_set<Coord, CoordHasher> hash_coords;
    for (auto y = 0; y < height; ++y) {
        for (auto x = 0; x < width; x++) {
            if (grid[y][x] == '#') {
                hash_coords.emplace(x, y);
            }
        }
    }

    int num_squares = 0;


    // Stores the first index of a square once we have exhausted
    // all squares starting with this.
    // Later, if we find a square that wants to include this point, we can skip it.
    std::unordered_set<Coord, CoordHasher> exhausted;

    // Construct a vector of coords for easier iteration
    std::vector<Coord> hash_coords_vec(hash_coords.begin(), hash_coords.end());
    const size_t kNumCoords = hash_coords.size();
    for (auto i = 0; i < kNumCoords; ++i) {
        auto [x1, y1] = hash_coords_vec[i];
        for (auto j = 0; j < kNumCoords; ++j) {
            if (i == j) continue;
            auto [x2, y2] = hash_coords_vec[j];
            if (exhausted.contains({x2, y2})) continue;

            auto A = x2 - x1;
            auto B = y2 - y1;
            auto x3 = x2 - B;
            auto y3 = y2 + A;
            if (exhausted.contains({x3, y3}))continue;

            auto x4 = x3 - A;
            auto y4 = y3 - B;
            if (exhausted.contains({x4, y4}))continue;

            if (hash_coords.contains({x3, y3}) &&
                hash_coords.contains({x4, y4})
            ) {
                num_squares++;
                std::cout << "Found (" << x1 << ", " << y1 << "), " <<
                        "(" << x2 << ", " << y2 << "), " <<
                        "(" << x3 << ", " << y3 << "), " <<
                        "(" << x4 << ", " << y4 << ")\n";
            }
        }
        exhausted.emplace(x1, y1);
    }

    std::cout << "Found " << num_squares << " squares\n";
    return 0;
}
