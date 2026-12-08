#pragma once
#include <filesystem>

#include "dependency_graph.hpp"

// Parse statements in the input file into nodes in a dependency graph.
class Parser {
public:
    static DependencyGraph Parse(const std::filesystem::path &path);
    static std::unique_ptr<Node> TryParseAbsPositionStatement(const std::string &line);
    static std::vector<std::unique_ptr<Node>> TryParseOffsetPositionStatement(const std::string &line);
    static std::vector<std::unique_ptr<Node>> TryParseBetweenPositionStatement(const std::string &line);
    static std::vector<std::unique_ptr<Node>> TryParseStatement(const std::string &line);
};
