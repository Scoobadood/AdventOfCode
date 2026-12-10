#include <cstdlib>
#include <iostream>

#include "cost_schedule.hpp"
#include "loader.hpp"

static bool check_for_constraint_violations(Board &board, int x, int y, Board::Trace t) {

    std::vector<std::tuple<int, int, Board::Trace>> placements;
    std::deque<std::pair<int,int>> check;

    auto undo_placements = [&]() {
        for ( const auto & [x,y,_] : placements) {
            board.SetTrace(x,y,Board::Trace::None);
        }
    };

    board.SetTrace(x,y,t);
    placements.emplace_back(x,y,t);

    check.emplace_back(x,y);
    while (!check.empty()) {
        auto [x,y] = check.front();
        check.pop_front();

        // If it's not empty, ignore it
        if ( board.TraceAt(x,y) != Board::Trace::None) continue;

        // If this cell has no viable moves we have a constraint violation
        auto viable =board.GetViableTracesFor(x,y);
        if ( viable.empty()) {
            undo_placements();
            return true;
        }

        //


    }
}

static bool evaluate_board(Board &board) {
    // If the board is full
    if (board.IsFull()) {
        return board.IsSingleLoop();
    }

    // Pick any empty slot
    auto [x, y] = board.FirstEmptySlot();
    auto viable = board.GetViableTracesFor(x, y);
    if (viable.empty()) return false;

    bool found = false;
    for (auto v: viable) {
        // Check for constraint violations that rise from adding this
        auto violations = check_constraint_violations(board, x, y, v);
        if (violations) continue;

        assert(board.SetTrace(x, y, v));
        found = evaluate_board(board);
        if (found) {
            break;
        }
        board.SetTrace(x, y, Board::Trace::None);
    }
    return found;
}

int main(int argc, const char *argv[]) {
    if (argc == 1) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    auto board = load_board(argv[1]);

    // Repeatedly sweep board until we can make no more placements
    int placed;
    int sweep = 0;
    do {
        placed = 0;
        for (auto y = 0; y < board.Height(); ++y) {
            for (auto x = 0; x < board.Width(); ++x) {
                if (!board.HasSpaceAt(x, y)) continue;

                auto viable = board.GetViableTracesFor(x, y);
                if (viable.size() == 1) {
                    board.SetTrace(x, y, *viable.begin());
                    placed++;
                }
            }
        }
        std::cout << "Sweep " << sweep << " placed " << placed << " traces.\n";
        sweep++;
    } while (placed != 0);


    // Build a stack of Boards to evaluate
    bool found = evaluate_board(board);
    if (!found) {
        std::cerr << "Failed. Check your code\n";
        return EXIT_FAILURE;
    }


    CostSchedule s{
        .baseCost = {
            {Board::Trace::Vertical, 2},
            {Board::Trace::Horizontal, 3},
            {Board::Trace::TopLeft, 5},
            {Board::Trace::TopRight, 7},
            {Board::Trace::BottomLeft, 11},
            {Board::Trace::BottomRight, 13},
        },
        .rowCost = 1,
        .columnCost = 1000,
    };

    board.Dump(std::cout);
    std::cout << "Time cost " << board.Price(s) << "ms\n";
    return EXIT_SUCCESS;
}
