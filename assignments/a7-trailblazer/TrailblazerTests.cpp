/*
 * TrailblazerTests.cpp — tests for Assignment 7: Trailblazer.
 */
#include "Trailblazer.h"
#include "SimpleTest.h"
using namespace std;

/*
 * A small weighted graph (a classic Dijkstra textbook example):
 *
 *        A --1-- B --3-- C
 *        |     / |       |
 *        4   2   5       1
 *        | /     |       |
 *        D --1-- E --6-- F
 *
 * Cheapest A->F is A-B-E-...? Let's just assert the algorithms agree.
 */
static WeightedGraph textbookGraph() {
    WeightedGraph g;
    g.addEdge("A", "B", 1);
    g.addEdge("A", "D", 4);
    g.addEdge("B", "C", 3);
    g.addEdge("B", "D", 2);
    g.addEdge("B", "E", 5);
    g.addEdge("C", "F", 1);
    g.addEdge("D", "E", 1);
    g.addEdge("E", "F", 6);
    return g;
}

PROVIDED_TEST("BFS finds a fewest-edges path") {
    WeightedGraph g = textbookGraph();
    Vector<string> path = breadthFirstSearch(g, "A", "F");
    EXPECT_EQUAL(path[0], "A");
    EXPECT_EQUAL(path[path.size() - 1], "F");
    // A-B-C-F is 3 edges; no 2-edge path from A to F exists.
    EXPECT_EQUAL(path.size(), 4);
}

PROVIDED_TEST("BFS returns empty when no path exists") {
    WeightedGraph g;
    g.addEdge("A", "B", 1);
    g.addNode("Z");                    // isolated
    EXPECT_EQUAL(breadthFirstSearch(g, "A", "Z").size(), 0);
}

PROVIDED_TEST("Dijkstra finds the lowest-cost path, not the fewest-edges one") {
    WeightedGraph g = textbookGraph();
    Vector<string> path = dijkstrasAlgorithm(g, "A", "F");
    // Cheapest route: A-B-C-F = 1+3+1 = 5 (beats A-B-E-F = 1+5+6 = 12).
    EXPECT_EQUAL(pathCost(g, path), 5);
    EXPECT_EQUAL(path[0], "A");
    EXPECT_EQUAL(path[path.size() - 1], "F");
}

PROVIDED_TEST("Trivial start==end path is a single node at zero cost") {
    WeightedGraph g = textbookGraph();
    Vector<string> path = dijkstrasAlgorithm(g, "C", "C");
    EXPECT_EQUAL(path, Vector<string>({ "C" }));
    EXPECT_EQUAL(pathCost(g, path), 0);
}

PROVIDED_TEST("A* matches Dijkstra's optimal cost with coordinates") {
    // A 4x1 corridor with a diagonal shortcut; coordinates make the heuristic
    // meaningful. A* must find the same optimal cost as Dijkstra.
    WeightedGraph g;
    g.addNode("S", 0, 0);
    g.addNode("P", 1, 0);
    g.addNode("Q", 2, 0);
    g.addNode("T", 3, 0);
    g.addEdge("S", "P", 1);
    g.addEdge("P", "Q", 1);
    g.addEdge("Q", "T", 1);
    g.addEdge("S", "T", 5);      // direct but expensive

    Vector<string> dj = dijkstrasAlgorithm(g, "S", "T");
    Vector<string> as = aStar(g, "S", "T");
    EXPECT_EQUAL(pathCost(g, as), pathCost(g, dj));
    EXPECT_EQUAL(pathCost(g, as), 3);            // S-P-Q-T
}

PROVIDED_TEST("Kruskal builds a minimum spanning tree of the right total cost") {
    WeightedGraph g = textbookGraph();
    Vector<WeightedGraph::Edge> mst = kruskal(g);
    // 6 nodes -> spanning tree has 5 edges.
    EXPECT_EQUAL(mst.size(), 5);
    double total = 0;
    for (const auto& e : mst) total += e.cost;
    // Optimal MST: A-B(1), D-E(1), C-F(1), B-D(2), B-C(3) = 8.
    EXPECT_EQUAL(total, 8);
}

STUDENT_TEST("A* expands no more cheaply than the optimal cost on a grid") {
    // Build a 6x6 grid where every step costs 1; compare corner-to-corner.
    WeightedGraph g;
    auto name = [](int r, int c){ return to_string(r) + "," + to_string(c); };
    for (int r = 0; r < 6; r++)
        for (int c = 0; c < 6; c++)
            g.addNode(name(r, c), c, r);
    for (int r = 0; r < 6; r++)
        for (int c = 0; c < 6; c++) {
            if (c + 1 < 6) g.addEdge(name(r, c), name(r, c + 1), 1);
            if (r + 1 < 6) g.addEdge(name(r, c), name(r + 1, c), 1);
        }
    Vector<string> dj = dijkstrasAlgorithm(g, name(0,0), name(5,5));
    Vector<string> as = aStar(g, name(0,0), name(5,5));
    EXPECT_EQUAL(pathCost(g, dj), 10);            // Manhattan distance
    EXPECT_EQUAL(pathCost(g, as), 10);
    // Path must be a valid 11-node monotone route.
    EXPECT_EQUAL(as.size(), 11);
}

STUDENT_TEST("Dijkstra and BFS agree when all edge weights are equal") {
    WeightedGraph g;
    g.addEdge("a", "b", 1);
    g.addEdge("b", "c", 1);
    g.addEdge("a", "c", 1);
    g.addEdge("c", "d", 1);
    // With unit weights, BFS's fewest-edges path is also cost-optimal.
    EXPECT_EQUAL(pathCost(g, dijkstrasAlgorithm(g, "a", "d")),
                 pathCost(g, breadthFirstSearch(g, "a", "d")));
}

STUDENT_TEST("Kruskal on a disconnected graph yields a spanning forest") {
    WeightedGraph g;
    g.addEdge("a", "b", 2);      // component 1
    g.addEdge("c", "d", 3);      // component 2
    Vector<WeightedGraph::Edge> forest = kruskal(g);
    EXPECT_EQUAL(forest.size(), 2);   // one edge per component (4 nodes, 2 comps)
}
