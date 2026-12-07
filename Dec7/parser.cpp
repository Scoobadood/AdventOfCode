#include "parser.hpp"

#include <fstream>
#include <iostream>
#include <regex>


const std::string kSymbol = R"(([A-Z]|SHOVEL))";
const std::string kNumber = R"(\d+)";
const std::string kAbsCoordinate = "(" + kNumber + "),(" + kNumber + ")";
const std::string kPlusMinus = R"([\+-])";
const std::string kOffset = "(" + kPlusMinus + kNumber + ")";
const std::string kRelCoordinate = kOffset + "," + kOffset;


bool
Parser::TryParseAbsPositionStatement(const std::string &line) {
    static const std::regex re("^" + kSymbol + " is at " + kAbsCoordinate + "$");
    std::smatch matches;
    if (std::regex_match(line, matches, re)) {
        std::cout << "Line '" << line << "' matched abs position statement.\n";
        std::cout << "  Symbol(" << matches[1] << ") is at x(" << matches[2] << "), y(" << matches[3] << ")\n";
        return true;
    }
    return false;
}

bool
Parser::TryParseOffsetPositionStatement(const std::string &line) {
    static const std::regex re("^" + kSymbol + " is " + kRelCoordinate + " from " + kSymbol + "$");
    std::smatch matches;
    if (std::regex_match(line, matches, re)) {
        std::cout << "Line '" << line << "' matched offset position statement.\n";
        std::cout << "  Symbol(" << matches[1] << ") is at xoffset(" << matches[2] << "), yoffset(" << matches[3] <<
                ") from symbol(" << matches[4] << ")\n";
        return true;
    }
    return false;
}

bool
Parser::TryParseBetweenPositionStatement(const std::string &line) {
    static const std::regex re("^" + kSymbol + " is between " + kSymbol + " and " + kSymbol + "$");
    std::smatch matches;
    if (std::regex_match(line, matches, re)) {
        std::cout << "Line '" << line << "' matched between position statement.\n";
        std::cout << "  Symbol(" << matches[1] << ") is between symbol(" << matches[2] << ") and symbol(" << matches[3] << ")\n";
        return true;
    }
    return false;
}

bool
Parser::TryParseStatement(const std::string &line) {
    if (TryParseAbsPositionStatement(line)) { return true; }
    if (TryParseOffsetPositionStatement(line)) { return true; }
    if (TryParseBetweenPositionStatement(line)) { return true; }
    std::cerr << "'" << line << "' did not match an expression.\n";
    return false;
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
    while (std::getline(in, line)) {
        TryParseStatement(line);
    }

    return {};
}
