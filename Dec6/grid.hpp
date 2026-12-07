#pragma once
#include <cassert>
#include <map>
#include <ranges>
#include <vector>

struct Vec2i {
    int x;
    int y;

    Vec2i operator-(const Vec2i &other) const {
        return {x - other.x, y - other.y};
    }

    Vec2i operator+(const Vec2i &other) const {
        return {x + other.x, y + other.y};
    }
};

class Grid {
public:
    Grid(std::size_t sz) : _sz{sz} {
        _data.resize(sz * sz);
    }

    int at(size_t x, size_t y) const {
        assert(x < _sz && y < _sz);
        return _data.at(index(x, y));
    }

    void set(size_t x, size_t y, int value) {
        assert(x < _sz && y < _sz);
        _data[index(x, y)] = value;
        _positions[value] = Vec2i(x, y);
    }

    Vec2i coordinateOf(int item) {
        return _positions.at(item);
    }

    void flipHorizontally() {
        // Grid
        for (auto row = 0; row < _sz; ++row) {
            for (auto col = 0; col < _sz / 2; ++col) {
                auto idx1 = index(col, row);
                auto idx2 = index(_sz - col - 1, row);
                auto t = _data.at(idx1);
                _data.at(idx1) = _data.at(idx2);
                _data.at(idx2) = t;
            }
        }
        // And positions
        for (auto &coord: _positions | std::views::values) {
            coord.x = _sz - coord.x - 1;
        }
    }

    void flipVertically() {
        for (auto col = 0; col < _sz; ++col) {
            for (auto row = 0; row < _sz / 2; ++row) {
                auto idx1 = index(col, row);
                auto idx2 = index(col, _sz - row - 1);
                auto t = _data.at(idx1);
                _data.at(idx1) = _data.at(idx2);
                _data.at(idx2) = t;
            }
        }
        // And positions
        for (auto &coord: _positions | std::views::values) {
            coord.y = _sz - coord.y - 1;
        }
    }

    void flipDiagonally() {
        for (auto row = 0; row < _sz; ++row) {
            for (auto col = row + 1; col < _sz; ++col) {
                auto idx1 = index(col, row);
                auto idx2 = index(row, col);
                auto t = _data.at(idx1);
                _data.at(idx1) = _data.at(idx2);
                _data.at(idx2) = t;
            }
        }
        // And positions
        for (auto &coord: _positions | std::views::values) {
            std::swap(coord.x, coord.y);
        }
    }

private:
    int index(size_t x, size_t y) const { return y * _sz + x; }
    size_t _sz;
    std::vector<int> _data;

    // Map of locations of items
    std::map<int, Vec2i> _positions;
};
