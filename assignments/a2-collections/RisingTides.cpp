/*
 * RisingTides.cpp — Assignment 2, Part Two: flood simulation
 * ----------------------------------------------------------
 * Given an elevation grid, a list of water sources, and a water height,
 * computes which cells end up underwater. A cell floods if it is at or below
 * the water height AND is reachable from a source by moving through cells
 * that are also at or below the water height, in the four cardinal
 * directions (no diagonals). Implemented as a breadth-first search from all
 * sources at once, using a Queue.
 */
#include "grid.h"
#include "gridlocation.h"
#include "queue.h"
#include "vector.h"
#include "SimpleTest.h"
using namespace std;

Grid<bool> floodedRegionsIn(const Grid<double>& terrain,
                            const Vector<GridLocation>& sources,
                            double height) {
    Grid<bool> flooded(terrain.numRows(), terrain.numCols(), false);
    Queue<GridLocation> frontier;

    // Seed the BFS with every source that is itself low enough to hold water.
    for (const GridLocation& src : sources) {
        if (terrain.inBounds(src) && terrain[src] <= height && !flooded[src]) {
            flooded[src] = true;
            frontier.enqueue(src);
        }
    }

    // Four cardinal neighbour offsets.
    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};

    while (!frontier.isEmpty()) {
        GridLocation cur = frontier.dequeue();
        for (int i = 0; i < 4; i++) {
            GridLocation next{cur.row + dr[i], cur.col + dc[i]};
            if (terrain.inBounds(next) && !flooded[next] &&
                terrain[next] <= height) {
                flooded[next] = true;
                frontier.enqueue(next);
            }
        }
    }
    return flooded;
}

/* ---- Provided tests ---- */

PROVIDED_TEST("No sources means nothing floods") {
    Grid<double> terrain = {{1, 1}, {1, 1}};
    Grid<bool> result = floodedRegionsIn(terrain, {}, 5.0);
    Grid<bool> expected = {{false, false}, {false, false}};
    EXPECT_EQUAL(result, expected);
}

PROVIDED_TEST("Water spreads through connected low ground") {
    Grid<double> terrain = {{0, 0, 0},
                            {0, 0, 0},
                            {0, 0, 0}};
    Grid<bool> result = floodedRegionsIn(terrain, {{0, 0}}, 1.0);
    Grid<bool> expected = {{true, true, true},
                           {true, true, true},
                           {true, true, true}};
    EXPECT_EQUAL(result, expected);
}

PROVIDED_TEST("A wall of high terrain blocks the water") {
    // A ridge of height 5 down the middle column separates left from right.
    Grid<double> terrain = {{0, 5, 0},
                            {0, 5, 0},
                            {0, 5, 0}};
    Grid<bool> result = floodedRegionsIn(terrain, {{0, 0}}, 1.0);
    Grid<bool> expected = {{true, false, false},
                           {true, false, false},
                           {true, false, false}};
    EXPECT_EQUAL(result, expected);
}

PROVIDED_TEST("Water does not move diagonally") {
    // Only diagonal connections between the two low basins -> no crossing.
    Grid<double> terrain = {{0, 9},
                            {9, 0}};
    Grid<bool> result = floodedRegionsIn(terrain, {{0, 0}}, 1.0);
    Grid<bool> expected = {{true, false},
                           {false, false}};
    EXPECT_EQUAL(result, expected);
}

PROVIDED_TEST("Height threshold is inclusive") {
    Grid<double> terrain = {{2.0, 2.0}, {2.0, 3.0}};
    // At height 2.0, the three 2.0 cells flood; the 3.0 cell stays dry.
    Grid<bool> result = floodedRegionsIn(terrain, {{0, 0}}, 2.0);
    Grid<bool> expected = {{true, true}, {true, false}};
    EXPECT_EQUAL(result, expected);
}

/* ---- Student tests ---- */

STUDENT_TEST("Multiple sources flood their own basins") {
    Grid<double> terrain = {{0, 9, 0},
                            {9, 9, 9},
                            {0, 9, 0}};
    // Sources at two opposite corners; each floods only its own isolated cell.
    Grid<bool> result = floodedRegionsIn(terrain, {{0, 0}, {2, 2}}, 1.0);
    Grid<bool> expected = {{true, false, false},
                           {false, false, false},
                           {false, false, true}};
    EXPECT_EQUAL(result, expected);
}

STUDENT_TEST("A source above the water line stays dry") {
    Grid<double> terrain = {{10, 10}, {10, 10}};
    Grid<bool> result = floodedRegionsIn(terrain, {{0, 0}}, 1.0);
    Grid<bool> expected = {{false, false}, {false, false}};
    EXPECT_EQUAL(result, expected);
}
