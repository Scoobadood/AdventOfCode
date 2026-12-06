
#include <cstdlib>
#include <iostream>


// So from part 1 we know how to find a diagonal of the grid
// We also know that the grid is 41x41
// We need to place three lights at
// The light with ID 1 goes at coordinates 47,30.
// The light with ID 2 goes at coordinates 29,59.
// The light with ID 3 goes at coordinates 56,35.
// Incidentally tells us that the top left is not at 0,0
//
// Now having a diagonal doesn't tell us which one so we effectively have the following orientations
// TL -> BR, BR -> TL, BL -> TR, TR -> BL
// We also have two possible grids for each orientation since we can always
// "flip" the grid around the diagonal
//

// We could fill out the rest of the grid recursively then flip and rotate it until we meet the three criteria
// How?
// Allocate 41x41  and populate the diagonal, assume it's top left to bottom right
// 1. Compute a second diagonal
//   aklnq
//    bmo
//     cp
//      X
//       d
//        e
//         f
//
// Start with k which is a neighbour of our original corner and is known
// find 'l' the third neighbour of k
// find 'm' the intersection of neighbours of l, b, c
// find 'n' the third  neighbour of 'l'
// find 'o' the neighbour of m and n that isn't l
// find 'p' the intersection of neighbours of o c X
//





int main( int argc, const char * argv[]) {
    if (argc == 1) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }



    return EXIT_SUCCESS;
}
