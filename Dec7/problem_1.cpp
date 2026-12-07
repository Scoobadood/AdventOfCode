#include <cstdlib>
#include <iostream>

#include "parser.hpp"

int main(int argc, const char *argv[]) {
    if (argc == 1) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    auto graph = Parser::Parse(argv[1]);

    auto location = graph.GetValueOf("SHOVEL");
    std::cout << location.x << ", " << location.y << "\n";

    return EXIT_SUCCESS;
}
