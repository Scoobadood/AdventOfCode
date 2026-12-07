#pragma once
#include <map>

class ConnectionMap {
public:
    ConnectionMap(const std::vector<std::string> &spec);

    // Return the first item that has only 2 neighbours in the connection map.
    // Neighbours are also returned
    int FindACornerWithNeighbours(std::pair<int, int> &neighbours) const;


    // Given three connected nodes in the map, find the fourth
    //  O--A--
    //  |  |
    //  B--?
    //  |
    int FindFourthCorner(int o, int a, int b) const;

    // Given a two or four connected node
    // and two of its connections, return either the other two or nullopt.
    //     A
    //     |
    //  B--X--?
    //     |
    //     ?
    std::optional<std::pair<int, int> > FindConnectionsExcludingAB(int a, int b, int x) const;


    // Return the single common neighbour of three nodes or throw if there isn't one
    //     A
    //     |
    //  B--?
    //     |
    //     C
    int FindCommonNeighbourOf(int a, int b, int c) const;

    // Given a 3-connected node and A, X1 and X2
    // Find the neighbour of A which is not X1 or X2.
    //  X1 -- A -- ?
    //        |
    //        X2
    // Given A, X1 and X2, find ? the neighbour of x that is not one of the excluded values
    int FindNeighbourWithTwoExclusions(int a, int x1, int x2) const;

    // Given a 4-connected node, A, X1, X2 nd X3
    // Find the neighbour of A which is not X1, X2 or X3
    //        X1
    //        |
    //  X2 -- A -- ?
    //        |
    //        X3
    // Given A, X1, X2 and X3, find ? the neighbour of x that is not one of the excluded values
    int FindNeighbourWithThreeExclusions(int a, int x1, int x2, int x3) const;


    // Return the Neighbours of a given node.
    std::vector<int> NeighboursOf(int node) const;

private:
    std::map<int, std::vector<int> > _edges;
};
