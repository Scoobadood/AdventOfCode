#include <fstream>
#include <iostream>
#include <map>

// Identify the three least commonly occurring numbers in a list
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
    int numValues= 0;
    while (data >> newValue) {
        auto count = frequencyCount.contains(newValue) ? frequencyCount[newValue] + 1: 1;
        frequencyCount[newValue] = count;
        numValues++;
    }

    // Extract bottom three
    int values[3]{0,0,0};
    int highestIndex = 0;
    // Sentinel value that is impossible
    int highestValue = numValues+1;
    int frequencies[3]{highestValue, highestValue, highestValue};

    for ( auto [value, count] : frequencyCount) {
        // Not a top three contender
        if ( count > highestValue ) continue;

        // It's in the top three so replace the current highest index
        frequencies[highestIndex] = count;
        values[highestIndex] = value;

        // Now update the highest index and value
        highestValue = count;
        auto checkIndex = (highestIndex+1)%3;
        if ( frequencies[checkIndex] > highestValue) {
            highestValue = frequencies[checkIndex];
            highestIndex = checkIndex;
        }
        checkIndex = (checkIndex+1)%3;
        if ( frequencies[checkIndex] > highestValue) {
            highestValue = frequencies[checkIndex];
            highestIndex = checkIndex;
        }
    }

    std::cout << "Three numbers are "<<values[0]<<" ("<<frequencies[0] <<"), "
    <<values[1]<<" ("<<frequencies[1] <<"), "
    <<values[2]<<" ("<<frequencies[2] <<") and the product is "<<values[0] * values[1] * values[2] << "\n";
    return EXIT_SUCCESS;
}
