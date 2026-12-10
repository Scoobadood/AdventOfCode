#include "board.hpp"

#include <iostream>
#include <vector>

#include "cost_schedule.hpp"

std::string NameFor(Board::Trace t) {
    switch (t) {
        case Board::Trace::TopLeft: return "TopLeft (F)";
        case Board::Trace::TopRight: return "TopRight (7)";
        case Board::Trace::BottomLeft: return "BottomLeft (L)";
        case Board::Trace::BottomRight: return "BottomRight (J)";
        case Board::Trace::Vertical: return "Vertical (|)";
        case Board::Trace::Horizontal: return "Horizontal (-)";
        case Board::Trace::None: return "None (.)";
        case Board::Trace::Obstacle: return "Obstacle (#)";
    }
}

Board::Board(int32_t width, int32_t height)
    : _width(width)
      , _height(height) {
    _traces.resize(_width * _height, Trace::None);
    _counts[Trace::None] = _width * _height;
    _counts[Trace::TopLeft] = _counts[Trace::TopRight]
                              = _counts[Trace::Vertical] = _counts[Trace::Horizontal]
                                                           = _counts[Trace::BottomLeft] = _counts[Trace::BottomRight]
                                                                 = _counts[Trace::Obstacle] = 0;
}

bool Board::IsLeftBlocked(int32_t x, int32_t y) const {
    if (x == 0) return true;
    auto t = _traces.at(y * _width + x - 1);
    return t != Trace::None && !(static_cast<uint8_t>(t) & HasRight);
}

bool Board::IsRightBlocked(int32_t x, int32_t y) const {
    if (x == _width - 1) return true;
    auto t = _traces.at(y * _width + x + 1);
    return t != Trace::None && !(static_cast<uint8_t>(t) & HasLeft);
}

bool Board::IsUpBlocked(int32_t x, int32_t y) const {
    if (y == 0) return true;
    auto t = _traces.at((y - 1) * _width + x);
    return t != Trace::None && !(static_cast<uint8_t>(t) & HasDown);
}

bool Board::IsDownBlocked(int32_t x, int32_t y) const {
    if (y == _height - 1) return true;
    auto t = _traces.at((y + 1) * _width + x);
    return t != Trace::None && !(static_cast<uint8_t>(t) & HasUp);
}

bool Board::IsValidPlacement(int32_t x, int32_t y, Trace t) const {
    // Can always place emty and obstacles
    if (t == Trace::None || t == Trace::Obstacle) return true;

    auto viable = GetViableTracesFor(x, y);
    return viable.contains(t);
}

bool Board::SetTrace(int32_t x, int32_t y, Trace t) {
    assert(x>=0 && x < _width && y >=0 && y < _height);

    if (IsValidPlacement(x, y, t)) {
        auto old = _traces.at(y * _width + x);
        _traces.at(y * _width + x) = t;

        _counts[old]--;
        _counts[t]++;
        return true;
    }
    std::cerr << "Can't place " << NameFor(t) << " at " << x << ", " << y << "\n";
    return false;
}


void Board::ApplyLeftConstraints(int32_t x, int32_t y, std::unordered_set<Trace> &viable) const {
    if (IsLeftBlocked(x, y)) {
        viable.erase(Trace::Horizontal);
        viable.erase(Trace::TopRight);
        viable.erase(Trace::BottomRight);
    }

    if (x > 0) {
        auto t = _traces.at(y * _width + x - 1);
        if (static_cast<std::underlying_type_t<Trace>>(t) & HasRight) {
            // This must have a left so can eliminate vertical and left corners
            viable.erase(Trace::Vertical);
            viable.erase(Trace::TopLeft);
            viable.erase(Trace::BottomLeft);
        }
    }
}

void Board::ApplyRightConstraints(int32_t x, int32_t y, std::unordered_set<Trace> &viable) const {
    if (IsRightBlocked(x, y)) {
        viable.erase(Trace::Horizontal);
        viable.erase(Trace::TopLeft);
        viable.erase(Trace::BottomLeft);
    }

    if (x < _width - 1) {
        auto t = _traces.at(y * _width + x + 1);
        if (static_cast<std::underlying_type_t<Trace>>(t) & HasLeft) {
            // This must have a right so can eliminate vertical and right corners
            viable.erase(Trace::Vertical);
            viable.erase(Trace::TopRight);
            viable.erase(Trace::BottomRight);
        }
    }
}

void Board::ApplyUpConstraints(int32_t x, int32_t y, std::unordered_set<Trace> &viable) const {
    if (IsUpBlocked(x, y)) {
        viable.erase(Trace::Vertical);
        viable.erase(Trace::BottomLeft);
        viable.erase(Trace::BottomRight);
    }

    if (y > 0) {
        auto t = _traces.at((y - 1) * _width + x);
        if (static_cast<std::underlying_type_t<Trace>>(t) & HasDown) {
            // This must have an up so can eliminate horizontal and top corners
            viable.erase(Trace::Horizontal);
            viable.erase(Trace::TopRight);
            viable.erase(Trace::TopLeft);
        }
    }
}

void Board::ApplyDownConstraints(int32_t x, int32_t y, std::unordered_set<Trace> &viable) const {
    if (IsDownBlocked(x, y)) {
        viable.erase(Trace::Vertical);
        viable.erase(Trace::TopLeft);
        viable.erase(Trace::TopRight);
    }

    if (y < _height - 1) {
        auto t = _traces.at((y + 1) * _width + x);
        if (static_cast<std::underlying_type_t<Trace>>(t) & HasUp) {
            // This must have a down so can eliminate horizontal and bottom corners
            viable.erase(Trace::Horizontal);
            viable.erase(Trace::BottomRight);
            viable.erase(Trace::BottomLeft);
        }
    }
}

std::unordered_set<Board::Trace> Board::GetViableTracesFor(int32_t x, int32_t y) const {
    // Assume all
    std::unordered_set<Trace> viable{
        Trace::TopLeft, Trace::BottomLeft, Trace::Horizontal,
        Trace::TopRight, Trace::BottomRight, Trace::Vertical
    };

    ApplyLeftConstraints(x, y, viable);
    ApplyRightConstraints(x, y, viable);
    ApplyUpConstraints(x, y, viable);
    ApplyDownConstraints(x, y, viable);

    return viable;
}


int64_t Board::Price(const CostSchedule &schedule) const {
    int64_t total = 0;
    for (auto y = 0; y < _height; ++y) {
        for (auto x = 0; x < _width; ++x) {
            auto t = _traces.at(y * _width + x);

            if (t == Trace::None || t == Trace::Obstacle) continue;

            auto base = schedule.baseCost.at(t);
            auto positionFactor = 1;
            positionFactor += (x * schedule.columnCost);
            positionFactor += (y * schedule.rowCost);
            total += base * positionFactor;
        }
    }
    return total;
}

void Board::Dump(std::ostream &out) const {
    const static std::unordered_map<Trace, char> symbols =
    {
        {Trace::None, '.'}, {Trace::Obstacle, '#'},
        {Trace::TopLeft, 'F'}, {Trace::Horizontal, '-'}, {Trace::TopRight, '7'},
        {Trace::BottomLeft, 'L'}, {Trace::BottomRight, 'J'}, {Trace::Vertical, '|'},

    };
    out << "\n";
    int i = 0;
    for (auto y = 0; y < _height; ++y) {
        for (auto x = 0; x < _width; ++x) {
            out << symbols.at(_traces.at(i));
            i++;
        }
        out << "\n";
    }
    out << "\n";
}

bool Board::IsSingleLoop() const {
    // It's a single loop if I can start anywhere, follow any edge and never meet myself and traverse all cells.
    // I suspect there are much nicer ways of solving this.
    std::unordered_set<int> visited;
    auto index = 0;
    auto cameFromIndex = -1;
    while (true) {
        if (visited.contains(index)) break;
        visited.emplace(index);
        auto t = _traces.at(index);

        // Take the first route available (that doesn't go backwards)
        auto t_as_uint8 = static_cast<std::underlying_type_t<Trace>>(t);

        if (t_as_uint8 & HasRight && cameFromIndex != index + 1) {
            cameFromIndex = index;
            index++;
        } else if (t_as_uint8 & HasLeft && cameFromIndex != index - 1) {
            cameFromIndex = index;
            index--;
        } else if (t_as_uint8 & HasUp && cameFromIndex != index - _width) {
            cameFromIndex = index;
            index -= _width;
        } else if (t_as_uint8 & HasDown && cameFromIndex != index + _width) {
            cameFromIndex = index;
            index += _width;
        } else return false;
    }

    auto max_visitable = _width * _height - _counts.at(Trace::Obstacle);
    return (visited.size() == max_visitable);
}

[[nodiscard]] std::pair<int, int> Board::FirstEmptySlot() const {
    int idx = 0;
    while (_traces.at(idx) != Trace::None) idx++;
    return {idx % _width, idx / _width};
}
