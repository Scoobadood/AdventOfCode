#include <cstdlib>
#include <iostream>

#include "parser.hpp"

int main(int argc, const char *argv[]) {
    if (argc == 1) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    auto graph = Parser::Parse(argv[1]);
    return EXIT_SUCCESS;
}
