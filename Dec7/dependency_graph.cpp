#include "dependency_graph.hpp"

#include <ranges>


void
DependencyGraph::AddNode(std::unique_ptr<Node> n) {
    if (_dependencies.contains(n->Symbol())) {
        std::cerr << "Not adding duplicate symbol '" << n->Symbol() << "'\n";
        return;
    }
    _dependencies[n->Symbol()] = n->Dependencies();
    _nodes_by_symbol.emplace(n->Symbol(), std::move(n));
}

Coord
DependencyGraph::GetValueOf(const std::string &symbol) {
    std::unordered_set<std::string> in_progress;
    std::unordered_map<std::string, Coord> results;

    // Recursively evaluate dependencies of a node then evaluate it
    std::function<Coord(const std::string &)>
            visit = [&](const std::string &sym) -> Coord {
                if (auto it = results.find(sym); it != results.end()) {
                    // Already done
                    return it->second;
                }

                // If insertion into in_progress fails, we have a loop
                if (!in_progress.insert(sym).second) {
                    throw std::runtime_error(std::format("Dependency cycle involving {}", sym));
                }

                // Evaluate deps. DFS eval
                for (const auto &dep: _dependencies.at(sym)) {
                    // visit stores its result before returning
                    (void) visit(dep);
                }
                in_progress.erase(sym);

                auto value = _nodes_by_symbol.at(sym)->ComputeLocation(results);
                results.emplace(sym, value);
                return value;
            };


    return visit(symbol);
}
