/*
 * Trailblazer.cpp — Assignment 7: Trailblazer (graphs & pathfinding).
 * -------------------------------------------------------------------
 * Four classic graph algorithms. BFS, Dijkstra, and A* all share the same
 * skeleton — a frontier of nodes to expand plus a "came from" map used to
 * reconstruct the path — differing only in how the frontier is prioritised:
 *
 *   BFS      : FIFO queue        -> fewest edges (unweighted shortest path)
 *   Dijkstra : min-PQ by g(n)    -> lowest total edge cost
 *   A*       : min-PQ by g+h(n)  -> Dijkstra guided toward the goal by a
 *              straight-line-distance heuristic (admissible, so still optimal)
 *
 * Kruskal builds a minimum spanning tree by adding edges cheapest-first,
 * skipping any that would form a cycle (detected with union-find).
 */
#include "Trailblazer.h"
#include "map.h"
#include "set.h"
#include "queue.h"
#include "priorityqueue.h"
#include "error.h"
#include <cmath>
using namespace std;

/* Rebuilds start..end from a came-from map, or {} if end was never reached. */
static Vector<string> reconstruct(const Map<string, string>& cameFrom,
                                  const string& start, const string& end,
                                  const Set<string>& reached) {
    if (!reached.contains(end)) return {};
    Vector<string> reversed;
    string cur = end;
    while (cur != start) {
        reversed.add(cur);
        cur = cameFrom[cur];
    }
    reversed.add(start);
    Vector<string> path;                       // reverse into start..end order
    for (int i = reversed.size() - 1; i >= 0; i--) path.add(reversed[i]);
    return path;
}

Vector<string> breadthFirstSearch(const WeightedGraph& graph,
                                  const string& start, const string& end) {
    if (!graph.contains(start) || !graph.contains(end)) error("BFS: unknown node");

    Queue<string> frontier;
    Set<string> visited;
    Map<string, string> cameFrom;
    frontier.enqueue(start);
    visited.add(start);

    while (!frontier.isEmpty()) {
        string cur = frontier.dequeue();
        if (cur == end) break;
        for (const string& next : graph.neighbors(cur)) {
            if (!visited.contains(next)) {
                visited.add(next);
                cameFrom[next] = cur;
                frontier.enqueue(next);
            }
        }
    }
    return reconstruct(cameFrom, start, end, visited);
}

/* Shared core for Dijkstra and A*. `useHeuristic` adds straight-line distance
 * to the goal to each priority, turning Dijkstra into A*. */
static Vector<string> bestFirst(const WeightedGraph& graph, const string& start,
                                const string& end, bool useHeuristic) {
    if (!graph.contains(start) || !graph.contains(end)) error("search: unknown node");

    Map<string, double> dist;          // best known g-cost to each node
    Map<string, string> cameFrom;
    Set<string> settled;               // nodes whose shortest cost is final
    PriorityQueue<string> frontier;

    auto heuristic = [&](const string& n) -> double {
        if (!useHeuristic) return 0.0;
        Point a = graph.coordsOf(n), b = graph.coordsOf(end);
        return std::hypot(a.x - b.x, a.y - b.y);   // admissible: never overestimates
    };

    dist[start] = 0.0;
    frontier.enqueue(start, heuristic(start));

    while (!frontier.isEmpty()) {
        string cur = frontier.dequeue();
        if (settled.contains(cur)) continue;   // stale duplicate entry
        settled.add(cur);
        if (cur == end) break;

        for (const string& next : graph.neighbors(cur)) {
            double stepCost = graph.neighbors(cur)[next];
            double cand = dist[cur] + stepCost;
            if (!dist.containsKey(next) || cand < dist[next]) {
                dist[next] = cand;
                cameFrom[next] = cur;
                frontier.enqueue(next, cand + heuristic(next));
            }
        }
    }
    return reconstruct(cameFrom, start, end, settled);
}

Vector<string> dijkstrasAlgorithm(const WeightedGraph& graph,
                                  const string& start, const string& end) {
    return bestFirst(graph, start, end, /*useHeuristic=*/false);
}

Vector<string> aStar(const WeightedGraph& graph,
                     const string& start, const string& end) {
    return bestFirst(graph, start, end, /*useHeuristic=*/true);
}

/* --- Kruskal's MST with union-find --- */

static string findRoot(Map<string, string>& parent, const string& x) {
    // Path-halving find.
    string root = x;
    while (parent[root] != root) {
        parent[root] = parent[parent[root]];
        root = parent[root];
    }
    return root;
}

Vector<WeightedGraph::Edge> kruskal(const WeightedGraph& graph) {
    // Sort edges by ascending cost.
    Vector<WeightedGraph::Edge> edges = graph.edges();
    edges.sort([](const WeightedGraph::Edge& a, const WeightedGraph::Edge& b) {
        return a.cost < b.cost;
    });

    Map<string, string> parent;
    for (const string& n : graph.nodes()) parent[n] = n;   // each node its own set

    Vector<WeightedGraph::Edge> mst;
    for (const WeightedGraph::Edge& e : edges) {
        string ra = findRoot(parent, e.a), rb = findRoot(parent, e.b);
        if (ra != rb) {                 // joining them adds no cycle
            parent[ra] = rb;            // union
            mst.add(e);
        }
    }
    return mst;
}

double pathCost(const WeightedGraph& graph, const Vector<string>& path) {
    double total = 0.0;
    for (int i = 0; i + 1 < path.size(); i++) {
        const Map<string, double>& nbrs = graph.neighbors(path[i]);
        if (!nbrs.containsKey(path[i + 1])) error("pathCost: path uses a missing edge");
        total += nbrs[path[i + 1]];
    }
    return total;
}
