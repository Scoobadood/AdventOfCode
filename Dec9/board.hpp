#pragma once

#include <cassert>
#include <numeric>
#include <ranges>
#include <unordered_set>
#include <vector>

struct CostSchedule;


class Board {
public:
    static constexpr uint8_t HasLeft = 1;
    static constexpr uint8_t HasRight = 2;
    static constexpr uint8_t HasUp = 4;
    static constexpr uint8_t HasDown = 8;

    // Bit pattern indicates edge connectors
    // if bit 7 is set its an obstacle
    // 7 6 5 4 3 2 1 0
    // O       D U R L
    enum class Trace : uint8_t {
        None = 0,
        Horizontal = (HasRight | HasLeft),
        BottomRight = (HasLeft | HasUp),
        BottomLeft = (HasRight | HasUp),
        TopRight = (HasLeft | HasDown),
        TopLeft = (HasRight | HasDown),
        Vertical = (HasUp | HasDown),
        Obstacle = 128
    };

    Board(int32_t width, int32_t height);

    [[nodiscard]] int32_t Height() const { return _height; }
    [[nodiscard]] int32_t Width() const { return _width; }

    [[nodiscard]] Trace TraceAt(int32_t x, int32_t y) const {
        assert(x>=0 && x < _width && y >=0 && y < _height);
        return _traces.at(y * _width + x);
    }

    [[nodiscard]] bool HasSpaceAt(int32_t x, int32_t y) const {
        assert(x>=0 && x < _width && y >=0 && y < _height);
        return _traces.at(y * _width + x) == Trace::None;
    }

    bool SetTrace(int32_t x, int32_t y, Trace t);

    [[nodiscard]] int64_t Price(const CostSchedule &pricer) const;

    // Doesn't return Obstacle or None
    [[nodiscard]] std::unordered_set<Trace> GetViableTracesFor(int32_t x, int32_t y) const;

    [[nodiscard]] bool IsFull() const {
        auto it = _counts.find(Trace::None);
        return it == _counts.end() || it->second == 0;
    }

    [[nodiscard]] bool IsSingleLoop() const;

    [[nodiscard]] std::pair<int, int> FirstEmptySlot() const;

    void Dump(std::ostream &out) const;

private:
    [[nodiscard]] bool IsLeftBlocked(int32_t x, int32_t y) const;

    [[nodiscard]] bool IsRightBlocked(int32_t x, int32_t y) const;

    [[nodiscard]] bool IsUpBlocked(int32_t x, int32_t y) const;

    [[nodiscard]] bool IsDownBlocked(int32_t x, int32_t y) const;

    void ApplyLeftConstraints(int32_t x, int32_t y, std::unordered_set<Trace> &viable) const;

    void ApplyRightConstraints(int32_t x, int32_t y, std::unordered_set<Trace> &viable) const;

    void ApplyUpConstraints(int32_t x, int32_t y, std::unordered_set<Trace> &viable) const;

    void ApplyDownConstraints(int32_t x, int32_t y, std::unordered_set<Trace> &viable) const;


    [[nodiscard]] bool IsValidPlacement(int32_t x, int32_t y, Trace t) const;

    int32_t _width;
    int32_t _height;
    // Counts of types of things.s
    std::unordered_map<Trace, int32_t> _counts;
    std::vector<Trace> _traces{};
};

std::string NameFor(Board::Trace t);
