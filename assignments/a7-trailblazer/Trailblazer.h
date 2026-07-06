/*
 * Trailblazer.h — Assignment 7: Trailblazer (graphs & pathfinding).
 * -----------------------------------------------------------------
 * The classic graph algorithms from CS106B, operating on a WeightedGraph:
 *   - breadthFirstSearch : fewest-edges path (ignores weights)
 *   - dijkstrasAlgorithm : lowest-cost path using edge weights
 *   - aStar              : lowest-cost path guided by a coordinate heuristic
 *   - kruskal            : a minimum spanning tree of the whole graph
 *
 * Paths are returned as a Vector<string> from start to end (inclusive), or an
 * empty Vector if no path exists. In the full assignment these drive an
 * animated GWindow map; the algorithms themselves are identical.
 */
#ifndef _trailblazer_h
#define _trailblazer_h

#include <string>
#include "WeightedGraph.h"
#include "vector.h"

Vector<std::string> breadthFirstSearch(const WeightedGraph& graph,
                                        const std::string& start,
                                        const std::string& end);

Vector<std::string> dijkstrasAlgorithm(const WeightedGraph& graph,
                                        const std::string& start,
                                        const std::string& end);

Vector<std::string> aStar(const WeightedGraph& graph,
                          const std::string& start,
                          const std::string& end);

/* Returns the edges of a minimum spanning tree (Kruskal's algorithm). */
Vector<WeightedGraph::Edge> kruskal(const WeightedGraph& graph);

/* Total cost of a path in the graph (sum of edge weights along it). */
double pathCost(const WeightedGraph& graph, const Vector<std::string>& path);

#endif // _trailblazer_h
