#include <fstream>
#include <iostream>

// Given a sequence of ROYGBV work out how far a robot travels
// The robot starts on Red
// A step's length is a combination of current colour plus target colour
int main(int argc, const char * argv[1]) {
    if ( argc == 1 ) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    // Read the file into a map
    // with a frequency count
    std::ifstream data(argv[1]);
    std::string input;
    data >> input;

    std::string s = "roygbvroygbv";
    auto letter_distance = [s](char from, char to) {
        auto from_index = s.find(from);
        auto to_index = s.find(to, from_index + 1);
        return to_index - from_index;
    };

    char last = 'r';
    uint32_t path_length = 0;
    for (const char c: input) {
        path_length += letter_distance(last, c);
        last = c;
    }

    std::cout << "Path length is " << path_length << "\n";

    return 0;
}
