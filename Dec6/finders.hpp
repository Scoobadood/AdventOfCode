#pragma once
#include <map>
#include <optional>

using ConnectionMap = std::map<int, std::vector<int> >;

//  O--A--
//  |  |
//  B--X
//  |
// Given O, A and B
int find_diagonal_element_from_neighbours(int o, int a, int b, const ConnectionMap& connections);

//  O--A--
//  |  |
//  B--X--Z
//  |  |
//     Y
// Given A, B and X, find Z and Y
// If X is in a corner then there are no other neighbors so return nullopt.
std::optional<std::pair<int, int> > find_neighbours_of_diagonal(int a, int b, int x, const ConnectionMap& connections);

// Find any node that has only two neighbours. Return is as a corner and also populate neighbours
int find_a_corner(const ConnectionMap &connection_map, std::pair<int, int> &neighbours);

// Return the single common neighbour of three nodes or throw if there isn't one
int find_common_neighbour_of( int a, int b, int c, const ConnectionMap & connections);


//  X1 -- A -- ?
//        |
//        X2
// Given A, X1 and X2, find ? the neighbour of x that is not one of the excluded values
int find_neighbour_with_exclusions(int a, int exclude1, int exclude2, const ConnectionMap& connections);

//        X1
//        |
//  X2 -- A -- ?
//        |
//        X3
// Given A, X1, X2 and X3, find ? the neighbour of x that is not one of the excluded values
int find_neighbour_with_exclusions(int a, int exclude1, int exclude2, int exclude3, const ConnectionMap& connections);
