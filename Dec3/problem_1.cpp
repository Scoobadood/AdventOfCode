//
// Each # could be one of four corners on one or more squares
// To count the total number of squares, it is sufficient to count sum
// the number of squares for which each hash is the top left. This weill
// prevent us from having to worry about finding duplicates.
//
// So algorithm is:
// num_squares = 0
// for each #
//    num_squares += squares_for_hash()

// A hash at (x,y) is the top left corner of a square iff
// there is another has at each of (x+n,y), (x+n,y+n), (x, y+n) for some n

// A naive approach to finding squares is:
// for (y in rows)
//    for (x in cols)
//        if grid[x][y] == '#'
//           for n=1 to grid_width - x - 1
//               if grid[x+n][y] == '#' && grid[x][y+n] == '#' && grid[x+n][y+n] == '#'
//                   num_squares++

// We can further improve this by realising that we don't need to check every row or col
// and n is limited by the minimum of the remaining rows and columns


#include <fstream>
#include <iostream>
#include <string>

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

    // utility for getting item at X,Y
    auto char_at = [grid, width, height](uint32_t x, uint32_t y) {
        if (x < 0 || x >= width || y < 0 || y >= height) throw std::out_of_range("Bad coordinate");
        return grid[y][x];
    };

    int num_squares = 0;
    for (auto y = 0; y < height - 1; ++y) {
        for (auto x = 0; x < width - 1; ++x) {
            if (char_at(x, y) != '#') continue;
            auto max_n = std::min(width - x - 1, height - y - 1);
            for (auto n = 1; n <= max_n; ++n) {
                if (char_at(x, y + n) == '#' &&
                    char_at(x + n, y) == '#' &&
                    char_at(x + n, y + n) == '#') {
                    num_squares++;
                }
            }
        }
    }
    std::cout << "Found " << num_squares << " squares\n";
    return 0;
}
