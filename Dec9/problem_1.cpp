#include <cstdlib>
#include <iostream>

#include "cost_schedule.hpp"
#include "loader.hpp"

int main(int argc, const char *argv[]) {
    if (argc == 1) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    auto board = load_board(argv[1]);

    // Repeatedly sweep board until we make no placements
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
