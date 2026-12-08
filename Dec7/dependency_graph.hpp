#pragma once
#include <iostream>
#include <unordered_set>

struct Coord {
    int x{0};
    int y{0};
};

class Node {
public:
    virtual ~Node() = default;

    std::string Symbol() const { return _symbol; }
    std::vector<std::string> Dependencies() const { return _dependencies; }

    virtual Coord ComputeLocation(std::unordered_map<std::string, Coord> resolved) const = 0;

protected:
    Node(const std::string &symbol) : _symbol{symbol} {
    }

    std::vector<std::string> _dependencies;

private:
    std::string _symbol;
};

class AbsoluteNode : public Node {
public:
    AbsoluteNode(const std::string &symbol, const Coord &location) : Node{symbol}, _location{location} {
    }

    Coord ComputeLocation(std::unordered_map<std::string, Coord> resolved) const override {
        return _location;
    }

    Coord Location() const { return _location; }

private:
    Coord _location;
};

class RelativeNode : public Node {
public:
    RelativeNode(const std::string &symbol, const std::string &dependent_symbol, const Coord &offset)
        : Node{symbol}, _offset{offset} {
        _dependencies.emplace_back(dependent_symbol);
    }

    Coord ComputeLocation(std::unordered_map<std::string, Coord> resolved) const override {
        if (auto iter = resolved.find(_dependencies[0]); iter != resolved.end()) {
            return Coord{
                iter->second.x + _offset.x,
                iter->second.y + _offset.y
            };
        }
        throw std::runtime_error(std::format("Unresolved dependency '{}' for '{}'", _dependencies[0], Symbol()));
    }

    Coord Offset() const { return _offset; }

private:
    Coord _offset;
};

class BetweenNode : public Node {
public:
    BetweenNode(const std::string &symbol,
                const std::string &first_dependent_symbol,
                const std::string &second_dependent_symbol)
        : Node{symbol} {
        _dependencies.emplace_back(first_dependent_symbol);
        _dependencies.emplace_back(second_dependent_symbol);
    }

    Coord ComputeLocation(std::unordered_map<std::string, Coord> resolved) const override {
        Coord c1, c2;
        if (auto iter = resolved.find(_dependencies[0]); iter == resolved.end()) {
            throw std::runtime_error(std::format("Unresolved dependency '{}' for '{}'", _dependencies[0], Symbol()));
        } else {
            c1 = iter->second;
        }
        if (auto iter = resolved.find(_dependencies[1]); iter == resolved.end()) {
            throw std::runtime_error(std::format("Unresolved dependency '{}' for '{}'", _dependencies[1], Symbol()));
        } else {
            c2 = iter->second;
        }
        return {(c1.x + c2.x) / 2, (c1.y + c2.y) / 2};
    }
};


class InARowNode : public Node {
public:
    InARowNode(const std::string &symbol,
               const std::string &first_dependent_symbol,
               const std::string &second_dependent_symbol)
        : Node{symbol} {
        _dependencies.emplace_back(first_dependent_symbol);
        _dependencies.emplace_back(second_dependent_symbol);
    }

    Coord ComputeLocation(std::unordered_map<std::string, Coord> resolved) const override {
        Coord c1, c2;
        if (auto iter = resolved.find(_dependencies[0]); iter == resolved.end()) {
            throw std::runtime_error(std::format("Unresolved dependency '{}' for '{}'", _dependencies[0], Symbol()));
        } else {
            c1 = iter->second;
        }
        if (auto iter = resolved.find(_dependencies[1]); iter == resolved.end()) {
            throw std::runtime_error(std::format("Unresolved dependency '{}' for '{}'", _dependencies[1], Symbol()));
        } else {
            c2 = iter->second;
        }
        // c1, c2 and this node are in a row (equally spaced)
        return {c1.x + (c2.x - c1.x) * 2, c1.y + (c2.y - c1.y) * 2};
    }
};

class DependencyGraph {
public:
    void AddNode(std::unique_ptr<Node> n);

    std::vector<std::string> AllSymbols() const;

    std::vector<Node *> NodesForSymbol(const std::string &symbol) const;

    std::optional<Coord> GetValueOf(const std::string &symbol);

private:
    // Node by symbol
    std::unordered_map<std::string, std::vector<std::unique_ptr<Node> > > _nodes_by_symbol;
};
