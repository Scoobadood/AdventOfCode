

#include <iostream>
#include <unordered_set>

#include "operations.hpp"
#include "button_parser.hpp"

int main(int argc, const char *argv[]) {
    if (argc == 1) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    auto ops = parse_operations_from_file(argv[1]);
    std::cout << "Fancy buttons...\n";
    for (const auto &op: ops) {
        std::cout << op->to_string() << "\n";
    }


    // All possible outputs
    std::unordered_set<int> outputs;

    // The outputs from the most recent round.
    std::unordered_set<int> round_outputs;

    // Start with 0
    round_outputs.emplace(0);

    // Three rounds
    for (auto i = 0; i < 3; i++) {
        // Apply each op to all outputs from the last round
        auto last_round_outputs = round_outputs;
        round_outputs.clear();
        for (auto input: last_round_outputs) {
            for (auto &op: ops) {
                round_outputs.emplace((*op)(input));
            }
        }
        // Now add the newly generated round outputs to the set of all outputs.
        outputs.insert(round_outputs.begin(), round_outputs.end());
    }

    // Answer in outputs
    auto sum = 0;
    for (const auto &o: outputs) {
        sum += o;
    }
    std::cout << "Sum is " << sum << " from " << outputs.size() << " distinct outputs\n";
}
