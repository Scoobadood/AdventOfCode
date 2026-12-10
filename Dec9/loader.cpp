#include "loader.hpp"
#include <fstream>

#include "board.hpp"

Board load_board(const std::filesystem::path &path) {
    std::ifstream in{path};
    if (!in) {
        throw std::runtime_error(std::format("Couldn't read file at {}", path.string()));
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        lines.push_back(std::move(line));
    }

    // Sanity check
    if (lines.empty()) {
        throw std::runtime_error(std::format("No data in file {}", path.string()));
    }
    auto width = lines[0].size();
    Board board(width, lines.size());
    for (int y = 0; const auto &l: lines) {
        if (l.size() != width) {
            throw std::runtime_error(std::format("Inconsistent line width {}", path.string()));
        }

        for (int x = 0; const char c: l) {
            bool is_valid = true;
            switch (c) {
                case 'F': is_valid = board.SetTrace(x, y, Board::Trace::TopLeft);
                    break;
                case '7': is_valid = board.SetTrace(x, y, Board::Trace::TopRight);
                    break;
                case 'L': is_valid = board.SetTrace(x, y, Board::Trace::BottomLeft);
                    break;
                case 'J': is_valid = board.SetTrace(x, y, Board::Trace::BottomRight);
                    break;
                case '-': is_valid = board.SetTrace(x, y, Board::Trace::Horizontal);
                    break;
                case '|': is_valid = board.SetTrace(x, y, Board::Trace::Vertical);
                    break;
                case '.': is_valid = board.SetTrace(x, y, Board::Trace::None);
                    break;
                case '#': is_valid = board.SetTrace(x, y, Board::Trace::Obstacle);
                    break;
                default:
                    throw std::runtime_error(std::format("Unexpected character '{}' at position {} in line {} of {}",
                                                         c, x, y, path.string()));
            }
            if (!is_valid) {
                throw std::runtime_error("Invalid data");
            }
            x++;
        }
        y++;
    }

    return board;
}
