#include <fstream>
#include <iostream>
#include <map>

// Identify the three most commonly occurring numbers in a list
// Multiply them together

int main(int argc, const char * argv[1]) {
    if ( argc == 1 ) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    // Naive approach. Read all the numbers into a map and store a count
    // Then iterate over the map to pick out the most frequent
    // three
    std::map<int, int> frequencyCount;

    // Read the file into a map
    // with a frequency count
    std::ifstream data(argv[1]);
    int newValue;
    int maxValue = 0;
    while (data >> newValue) {
        auto count = frequencyCount.contains(newValue) ? frequencyCount[newValue] + 1: 1;
        frequencyCount[newValue] = count;
    }

    // Extract top three
    int values[3]{0,0,0};
    int frequencies[3]{0,0,0};
    int lowestIndex = 0;
    int lowestValue = 0;

    for ( auto [value, count] : frequencyCount) {
        // Not a top three contender
        if ( count < lowestValue ) continue;

        // Its in the top three so replace the current lowest index
        frequencies[lowestIndex] = count;
        values[lowestIndex] = value;


        // Now update the lowest index and value
        lowestValue = count;
        auto checkIndex = (lowestIndex+1)%3;
        if ( frequencies[checkIndex] < lowestValue) {
            lowestValue = frequencies[checkIndex];
            lowestIndex = checkIndex;
        }
        checkIndex = (checkIndex+1)%3;
        if ( frequencies[checkIndex] < lowestValue) {
            lowestValue = frequencies[checkIndex];
            lowestIndex = checkIndex;
        }
    }



    std::cout << "Three numbers are "<<values[0]<<" ("<<frequencies[0] <<"), "
    <<values[1]<<" ("<<frequencies[1] <<"), "
    <<values[2]<<" ("<<frequencies[2] <<") and the product is "<<values[0] * values[1] * values[2] << "\n";
    return EXIT_SUCCESS;
}
