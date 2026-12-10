#pragma once
#include "board.hpp"

struct CostSchedule {
    std::unordered_map<Board::Trace, int> baseCost;
    int32_t rowCost;
    int32_t columnCost;
};
