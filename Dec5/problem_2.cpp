// The challenge here is to generate every number possible
// and sum them
//
// Brute force approach is:
// Maintain a set of generated numbers
// Maintain a queue of values that we have to check
// Add 0 to the queue
// While the queue has elements
//   input = queue.pop()
//     for each op, apply it to input giving output
//       if output > 9999 skip
//       if output is in the set of generated numbers skip
//       store output in vector as a reachable value
//       add output to queue for further prodding

#include <cstdlib>
#include <iostream>
#include <unordered_set>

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

    // Inputs to process
    std::queue<int> inputs;
    inputs.push(0);

    while ( !inputs.empty() ) {
        int next = inputs.front();
        inputs.pop();

        for (auto &op: ops) {
            int new_output = (*op)(next);
            // Skip too big number
            if ( new_output > 9999) continue;
            // Skip if we saw this already
            if ( outputs.contains(new_output)) continue;

            outputs.emplace(new_output);
            inputs.push(new_output);
        }
    }

    // Answer in outputs
    auto sum = 0;
    for (const auto &o: outputs) {
        sum += o;
    }
    std::cout << "Sum is " << sum << " from " << outputs.size() << " distinct outputs\n";
}


