#include "dependency_graph.hpp"

#include <ranges>


void
DependencyGraph::AddNode(std::unique_ptr<Node> n) {
    _nodes_by_symbol[n->Symbol()].push_back(std::move(n));
}

std::vector<std::string>
DependencyGraph::AllSymbols() const {
    auto k = std::views::keys(_nodes_by_symbol);
    return std::vector(k.begin(), k.end());
}


std::vector<Node *>
DependencyGraph::NodesForSymbol(const std::string &symbol) const {
    std::vector<Node *> nodes;
    if (auto iter = _nodes_by_symbol.find(symbol); iter != _nodes_by_symbol.end()) {
        for (const auto &n: iter->second) {
            nodes.emplace_back(n.get());
        }
    }
    return nodes;
}

std::optional<Coord>
DependencyGraph::GetValueOf(const std::string &symbol) {
    std::unordered_set<std::string> in_progress;
    std::unordered_map<std::string, Coord> results;

    // Recursively evaluate dependencies of a node then evaluate it
    std::function<std::optional<Coord>(const std::string &, int)>
            visit = [&](const std::string &sym, int depth)-> std::optional<Coord> {
                const std::string pad(depth * 2, ' ');


                if (const auto it = results.find(sym); it != results.end()) {
                    // Already done
#ifdef PLEASE_EXPLAIN
                    std::cout << pad << sym << ": cached\n";
#endif
                    return it->second;
                }

                // There may be multiple candidates for rules for this node.
                // We expect at most one to be successful so we evaluate
                // them until we find that one.
                const auto candidates = _nodes_by_symbol.find(sym);
                if (candidates == _nodes_by_symbol.end()) {
                    // Request for a node that doesn't exist
#ifdef PLEASE_EXPLAIN
                    std::cout << pad << sym << ": no such node\n";
#endif
                    return std::nullopt;
                }

                if (!in_progress.insert(sym).second) {
                    // There's a cycle on this path, fail.
#ifdef PLEASE_EXPLAIN
                    std::cout << pad << sym << ": cycle\n";
#endif
                    return std::nullopt;
                }

#ifdef PLEASE_EXPLAIN
                std::cout << pad << "checking " << sym << "\n";
#endif

                std::optional<Coord> value;
                for (const auto &candidate: candidates->second) {
                    // Try to resolve all dependencies
                    // all_of will stop at the first dependency that fails
                    // Empty dep lists will succeed
                    const bool all_resolved = std::ranges::all_of(
                        candidate->Dependencies(),
                        [&](const std::string &dep) {
                            return visit(dep, depth + 1).has_value();
                        }
                    );

                    // All deps resolved so compute my value and finish
                    if (all_resolved) {
                        value = candidate->ComputeLocation(results);
                        results.emplace(sym, *value);
                        break;
                    }
                }
                // if all candidates failed, value is nullopt
#ifdef PLEASE_EXPLAIN
                std::cout << pad << sym << (value ? ": success\n" : ": failed\n");
#endif
                in_progress.erase(sym);
                return value;
            };

    return visit(symbol, 0);
}
