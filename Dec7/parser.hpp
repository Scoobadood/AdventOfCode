#pragma once
#include <filesystem>

#include "dependency_graph.hpp"

// Parse statements in the input file into nodes in a dependency graph.
class Parser {
public:
    static DependencyGraph Parse(const std::filesystem::path &path);
    static bool TryParseAbsPositionStatement(const std::string &line);
    static bool TryParseOffsetPositionStatement(const std::string &line);
    static bool TryParseBetweenPositionStatement(const std::string &line);
    static bool TryParseStatement(const std::string &line);
};
