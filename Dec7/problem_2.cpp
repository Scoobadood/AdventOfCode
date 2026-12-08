#include <cstdlib>
#include <iostream>

#include "parser.hpp"


// Returns each unknown's value, or nullopt if the equations don't determine it.
// Throws if the equations contradict each other.
std::vector<std::optional<Coord> >
solve(std::vector<std::vector<double> > &matrix,
    size_t num_unknowns) {
    // Handling zeroish values
    const double EPS = 1e-9;

    const auto x_column = num_unknowns;
    const auto y_column = num_unknowns + 1;

    // TRack pivots we used already
    std::vector<size_t> pivot_cols;

    size_t row = 0;
    for (auto col = 0; col < num_unknowns && row < matrix.size(); ++col) {
        size_t pivot_row = row;

        for (size_t r = row + 1; r < matrix.size(); ++r) {
            if (std::abs(matrix[r][col]) > std::abs(matrix[pivot_row][col])) {
                pivot_row = r;
            }
        }

        // Ignore zero(ish)
        if (std::abs(matrix[pivot_row][col]) < EPS) {
            // no pivot: free column
            continue;
        }

        // Bring the pivot row up.
        std::swap(matrix[row], matrix[pivot_row]);

        // pick the pivot value in the cro and divide the row through by it to make it 1.
        const double pivot_value = matrix[row][col];
        for (auto &v: matrix[row]) {
            v /= pivot_value;
        }

        for (size_t r = 0; r < matrix.size(); ++r) {
            // clear column in all other rows
            if (r == row || matrix[r][col] == 0.0) {
                continue;
            }
            const double f = matrix[r][col];
            for (size_t c = 0; c < num_unknowns + 2; ++c) {
                matrix[r][c] -= f * matrix[row][c];
            }
        }
        // Stash
        pivot_cols.push_back(col);
        ++row;
    }

    for (size_t r = row; r < matrix.size(); ++r) {
        if (std::abs(matrix[r][x_column]) > EPS || std::abs(matrix[r][y_column]) > EPS) {
            throw std::runtime_error("Equations are inconsistent");
        }
    }

    std::vector is_pivot(num_unknowns, false);
    for (const auto &c: pivot_cols) {
        is_pivot[c] = true;
    }

    // Build outputs
    std::vector<std::optional<Coord> > result(num_unknowns);
    for (auto r = 0; r < pivot_cols.size(); ++r) {
        bool determined = true;
        for (auto c = 0; c < num_unknowns; ++c) {
            if (!is_pivot[c] && std::abs(matrix[r][c]) > EPS) {
                // depends on a free unknown
                determined = false;
                break;
            }
        }
        if (determined) {
            result[pivot_cols[r]] = Coord{
                static_cast<int>(std::lround(matrix[r][x_column])),
                static_cast<int>(std::lround(matrix[r][y_column]))
            };
        }
    }
    return result;
}

int main(int argc, const char *argv[]) {
    if (argc == 1) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    auto graph = Parser::Parse(argv[1]);

    // We want a matrix of num_symbols columns with a formula per row.
    // Then we want to run gaussian elimination on the thing
    // Once we're in diagonal form we should be able to read off X
    // This is going to be sloppy because I'm up against it for time

    // Construct a set of simulatenous equations from the nodes in graph.
    auto all_symbols = graph.AllSymbols();

    // Matrix has num_symbols +2 columns - one per symbol then an x and y coord
    std::unordered_map<std::string, int> column_indices;
    auto i = 0;
    for (const auto &s: all_symbols) {
        column_indices.emplace(s, i);
        i++;
    }

    // Our matrix, a splendid vector of arrays of coords. Big ones.
    const size_t num_columns = all_symbols.size() + 2;
    const size_t x_column = num_columns - 2;
    const size_t y_column = num_columns - 1;
    std::vector<std::vector<double> > matrix;

    // Iterate over every Node in our map and generate a row of this matrix
    for (const auto &symbol: all_symbols) {
        for (const auto &node: graph.NodesForSymbol(symbol)) {
            std::vector<double> row(num_columns, 0);

            // add symbol
            auto column = column_indices.at(symbol);
            row[column] = 1;

            // Filthy dirty introspection of our lovely type hierarchy.
            if (auto *abs = dynamic_cast<const AbsoluteNode *>(node)) {
                // sym - coord = 0
                Coord c = abs->Location();
                row[x_column] = c.x;
                row[y_column] = c.y;
            } else if (auto *between = dynamic_cast<const BetweenNode *>(node)) {
                // sym = 0.5(a+b)
                // sym -.5a -.5b = 0
                for (auto &d: between->Dependencies()) {
                    auto cd = column_indices.at(d);
                    row[cd] = -0.5;
                }
            } else if (auto *rel = dynamic_cast<const RelativeNode *>(node)) {
                // sym = a + coord
                // sym -a -coord = 0
                auto d = rel->Dependencies()[0];
                auto cd = column_indices.at(d);
                row[cd] = -1;
                Coord c = rel->Offset();
                row[x_column] = c.x;
                row[y_column] = c.y;
            } else if (auto *inarow = dynamic_cast<const InARowNode *>(node)) {
                // sym = a + 2*(b-a) = a + 2b - 2a = -a +2b
                // sym +a - 2b = 0
                auto a = inarow->Dependencies()[0];
                auto b = inarow->Dependencies()[1];
                auto ca = column_indices.at(a);
                row[ca] = 1;
                auto cb = column_indices.at(b);
                row[cb] = -2;
            }
            matrix.push_back(row);
        }
    }

    // Now we need to solve this thing
    const auto solution = solve(matrix, num_columns - 2);
    if (const auto &v = solution[column_indices.at("X")])
        std::cout << "X is at " << v->x << "," << v->y << "\n";
    else
        std::cout << "Still no idea\n";
    return EXIT_SUCCESS;
}
