#include "parser.hpp"

#include <fstream>
#include <iostream>
#include <regex>


const std::string kSymbol = R"(([A-Z]+))";
const std::string kNumber = R"(\d+)";
const std::string kAbsCoordinate = "(" + kNumber + "),(" + kNumber + ")";
const std::string kPlusMinus = R"([\+-])";
const std::string kOffset = "(" + kPlusMinus + kNumber + ")";
const std::string kRelCoordinate = kOffset + "," + kOffset;


std::unique_ptr<Node>
Parser::TryParseAbsPositionStatement(const std::string &line) {
    static const std::regex re("^" + kSymbol + " is at " + kAbsCoordinate + "$");
    std::smatch matches;
    if (std::regex_match(line, matches, re)) {
#ifdef PLEASE_EXPLAIN
        std::cout << "Line '" << line << "' matched abs position statement.\n";
        std::cout << "  Symbol(" << matches[1] << ") is at x(" << matches[2] << "), y(" << matches[3] << ")\n";
#endif
        Coord c{
            std::stoi(matches[2]),
            std::stoi(matches[3])
        };
        return std::make_unique<AbsoluteNode>(matches[1], c);
    }
    return nullptr;
}

std::vector<std::unique_ptr<Node> >
Parser::TryParseOffsetPositionStatement(const std::string &line) {
    static const std::regex re("^" + kSymbol + " is " + kRelCoordinate + " from " + kSymbol + "$");
    std::smatch matches;
    if (std::regex_match(line, matches, re)) {
#ifdef PLEASE_EXPLAIN
        std::cout << "Line '" << line << "' matched offset position statement.\n";
        std::cout << "  Symbol(" << matches[1] << ") is at xoffset(" << matches[2] << "), yoffset(" << matches[3] <<
                ") from symbol(" << matches[4] << ")\n";
#endif
        Coord offset{
            std::stoi(matches[2]),
            std::stoi(matches[3])
        };

        // Twofer
        std::vector<std::unique_ptr<Node> > offset_nodes;
        offset_nodes.push_back(std::make_unique<RelativeNode>(matches[1], matches[4], offset));
        Coord inverseOffset{-offset.x, -offset.y};
        offset_nodes.push_back(std::make_unique<RelativeNode>(matches[4], matches[1], inverseOffset));
        return offset_nodes;
    }

    return {};
}

std::vector<std::unique_ptr<Node>>
Parser::TryParseBetweenPositionStatement(const std::string &line) {
    static const std::regex re("^" + kSymbol + " is between " + kSymbol + " and " + kSymbol + "$");
    std::smatch matches;
    if (std::regex_match(line, matches, re)) {
#ifdef PLEASE_EXPLAIN
        std::cout << "Line '" << line << "' matched between position statement.\n";
        std::cout << "  Symbol(" << matches[1] << ") is between symbol(" << matches[2] << ") and symbol(" << matches[3]
                << ")\n";
#endif
        std::vector<std::unique_ptr<Node>> nodes;
        std::string left =matches[2];
        std::string right =matches[3];
        std::string middle =matches[1];

        nodes.emplace_back( std::make_unique<BetweenNode>(middle, left, right));
        nodes.emplace_back( std::make_unique<InARowNode>(left, right, middle));
        nodes.emplace_back( std::make_unique<InARowNode>(right, left, middle));
        return nodes;
    }
    return {};
}

std::vector<std::unique_ptr<Node> >
Parser::TryParseStatement(const std::string &line) {
    std::vector<std::unique_ptr<Node> > ns;

    auto n = TryParseAbsPositionStatement(line);
    if (n) {
        ns.push_back(std::move(n));
        return ns;
    }

    ns = TryParseBetweenPositionStatement(line);
    if (!ns.empty()) return ns;

    ns = TryParseOffsetPositionStatement(line);
    if (!ns.empty()) return ns;

    std::cerr << "'" << line << "' did not match an expression.\n";
    return {};
}

/*
 * Grammar for statements is:
 * statement := abs_position_statement | offset_position_statement | between_position_statement
 * abs_position_statement := Symbol " is at " Coordinates
 * offset_position_statement := Symbol " is " Offset " from " Symbol
 * between_position_statement := Symbol " is between " Symbol " and " Symbol
 * Symbol := [A..Z|SHOVEL]
 * Coordinates := Number","Number
 * Offset := +|- Number
 * Number := Digit[Digit]*
 */
DependencyGraph
Parser::Parse(const std::filesystem::path &path) {
    std::ifstream in{path};
    std::string line;

    DependencyGraph g;

    while (std::getline(in, line)) {
        auto nodes = TryParseStatement(line);
        for (auto &n: nodes) {
            g.AddNode(std::move(n));
        }
    }
    return g;
}
