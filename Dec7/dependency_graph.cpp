#include "dependency_graph.hpp"

#include <ranges>


void
DependencyGraph::AddNode(std::unique_ptr<Node> n) {
    _nodes_by_symbol[n->Symbol()].push_back(std::move(n));
}

std::optional<Coord>
DependencyGraph::GetValueOf(const std::string &symbol) {
    std::unordered_set<std::string> in_progress;
    std::unordered_map<std::string, Coord> results;

    // Recursively evaluate dependencies of a node then evaluate it
    std::function<std::optional<Coord>(const std::string &)>
            visit = [&](const std::string &sym)-> std::optional<Coord> {
                if (const auto it = results.find(sym); it != results.end()) {
                    // Already done
                    return it->second;
                }

                const auto candidates = _nodes_by_symbol.find(sym);
                if (candidates == _nodes_by_symbol.end()) {
                    // no definition: dead end
                    return std::nullopt;
                }

                if (!in_progress.insert(sym).second) {
                    // cycle on this path: dead end
                    return std::nullopt;
                }

                std::optional<Coord> value;
                for (const auto &candidate: candidates->second) {
                    // all_of stops at the first dependency that fails; true for an empty list
                    const bool all_resolved = std::ranges::all_of(
                        candidate->Dependencies(),
                        [&](const std::string &dep) { return visit(dep).has_value(); }
                    );

                    if (all_resolved) {
                        value = candidate->ComputeLocation(results);
                        results.emplace(sym, *value);
                        break;
                    }
                }
                in_progress.erase(sym);
                return value;
            };

    return visit(symbol);
}
