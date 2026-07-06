/*
 * WeightedGraph.h — a small undirected weighted graph for the Trailblazer
 * pathfinding algorithms.
 * -----------------------------------------------------------------------
 * Nodes are named by string. Each node may optionally carry (x, y) world
 * coordinates so A* can use straight-line distance as an admissible heuristic
 * (as the real Trailblazer does with grid cells). Edges are undirected with a
 * nonnegative cost.
 *
 * This is the graph model the algorithms in Trailblazer.cpp operate on. In the
 * full assignment the graph is a maze/terrain grid drawn in a GWindow; here we
 * keep the graph abstract so the algorithms can be verified on the console.
 */
#ifndef _weighted_graph_h
#define _weighted_graph_h

#include <string>
#include "map.h"
#include "set.h"
#include "vector.h"
#include "error.h"

struct Point { double x = 0, y = 0; };

class WeightedGraph {
public:
    /* Adds a node (idempotent). Optional coordinates power the A* heuristic. */
    void addNode(const std::string& name, double x = 0, double y = 0) {
        if (!_adj.containsKey(name)) _adj[name] = {};
        _coords[name] = Point{ x, y };
    }

    /* Adds an undirected edge of the given cost, creating endpoints if needed. */
    void addEdge(const std::string& a, const std::string& b, double cost) {
        if (cost < 0) error("WeightedGraph::addEdge: cost cannot be negative");
        addNode(a); addNode(b);
        _adj[a][b] = cost;
        _adj[b][a] = cost;
    }

    bool contains(const std::string& n) const { return _adj.containsKey(n); }
    int  size() const { return _adj.size(); }

    /* Neighbours of n, each with its edge cost. */
    const Map<std::string, double>& neighbors(const std::string& n) const {
        if (!_adj.containsKey(n)) error("WeightedGraph::neighbors: no such node");
        return _adj[n];
    }

    Vector<std::string> nodes() const { return _adj.keys(); }

    Point coordsOf(const std::string& n) const { return _coords[n]; }

    /* All undirected edges as (a, b, cost), each listed once (a < b). */
    struct Edge { std::string a, b; double cost; };
    Vector<Edge> edges() const {
        Vector<Edge> result;
        for (const std::string& a : _adj) {
            for (const std::string& b : _adj[a]) {
                if (a < b) result.add(Edge{ a, b, _adj[a][b] });
            }
        }
        return result;
    }

private:
    Map<std::string, Map<std::string, double>> _adj;
    Map<std::string, Point> _coords;
};

#endif // _weighted_graph_h
