#include <cstdlib>
#include <iostream>
#include <string>

#include "loader.hpp"

// The problem is to find the shortest string of chars from roygbv that
// when repeated matches another string, barcode, up to the length of that string
// and given wildcards in barcode that match anything.
// There is guaranteed to be a solution of length len(barcode).
// The shortest *possible* solution has length equal to the number of distinct colours in barcode
// In the special case that barcode is entirely wildcards, the solution is any single character string.

// An approach:
// Given a barcode length bl
// With nd distinct characters
// try_length = nd
// while( tryLength < bl)
//   possible_solution = string(try_length, '?')
//   For each non-wildcard character in the barcode, c
//     let p = position_in_barcode(c)
//     then if( possible_solution[p % try_length] != c and possible_solution[p%try_length] != ? )
//        failed, break
//    try_length ++;


enum {
    red = 1 << 0,
    orange = 1 << 1,
    yellow = 1 << 2,
    green = 1 << 3,
    blue = 1 << 4,
    violet = 1 << 5,
};

static uint32_t count_distinct_chars(const std::string &barcode) {
    uint32_t distinct = 0;
    uint8_t seen = 0;
    for (char c: barcode) {
        switch (c) {
            case 'r': if ((seen & red) == 0) {
                    distinct++;
                    seen |= red;
                }
                break;
            case 'o': if ((seen & orange) == 0) {
                    distinct++;
                    seen |= orange;
                }
                break;
            case 'y': if ((seen & yellow) == 0) {
                    distinct++;
                    seen |= yellow;
                }
                break;
            case 'g': if ((seen & green) == 0) {
                    distinct++;
                    seen |= green;
                }
                break;
            case 'b': if ((seen & blue) == 0) {
                    distinct++;
                    seen |= blue;
                }
                break;
            case 'v': if ((seen & violet) == 0) {
                    distinct++;
                    seen |= violet;
                }
                break;
            default: break;
        }
    }
    return distinct;
}

static bool has_solution(const std::string &barcode, uint32_t try_length, std::string &solution) {
    solution = std::string(try_length, '?');
    for (auto i = 0; i < barcode.length(); ++i) {
        if (barcode[i] == '?') continue;
        auto solution_idx = i % try_length;
        if (solution[solution_idx] != '?' && solution[solution_idx] != barcode[i]) {
            return false;
        }
        solution[solution_idx] = barcode[i];
    }
    return true;
}

uint32_t instructions_for_barcode(const std::string &barcode) {
    const auto barcode_length = barcode.length();
    const auto distinct_chars = count_distinct_chars(barcode);
    if (distinct_chars == 0 || distinct_chars == 1) {
        // Any repeating character will do.
        std::cout << "A solution with 1 instructions is possible\n";
        return 1;
    }

    // It's feasible that with 2 chars, we could have a 2 length solution
    // so start exploring the space there.
    auto try_length = distinct_chars;
    while (try_length < barcode_length) {
        std::string solution;
        if (has_solution(barcode, try_length, solution)) {
            std::cout << "A solution is " << solution << " with " << try_length << " instructions\n";
            return try_length;
        }
        try_length++;
    }
    return barcode_length;
}

int main(int argc, const char * argv[]) {
    if ( argc == 1 ) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    std::vector<std::string> barcodes;
    load_input(argv[1], barcodes);

    uint32_t total_instructions = 0;

    for ( const auto& bc : barcodes) {
        total_instructions += instructions_for_barcode(bc);
    }

    std::cerr << "Total instructions required : " << total_instructions << "\n";

    return EXIT_SUCCESS;
}
