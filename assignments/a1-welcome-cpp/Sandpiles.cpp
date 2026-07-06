/*
 * Sandpiles.cpp — Assignment 1, Part Four: "Sandpiles"
 * ----------------------------------------------------
 * Abelian sandpile model. Each cell of the grid holds a number of sand
 * grains. dropSandOn(world, row, col) adds one grain to (row, col). If a
 * cell ever holds MORE than three grains it topples: it loses four grains
 * (one to each of its four cardinal neighbours), and each of those neighbours
 * receives a grain, which may cause them to topple in turn. Grains that would
 * fall off the edge of the grid are lost. Out-of-bounds drop coordinates are
 * ignored. Implemented recursively, per spec.
 */
#include "grid.h"
#include "SimpleTest.h"
using namespace std;

void dropSandOn(Grid<int>& world, int row, int col) {
    if (!world.inBounds(row, col)) return;          // off-grid: grain is lost

    world[row][col]++;
    if (world[row][col] <= 3) return;               // stable, nothing to do

    // Topple: distribute four grains, one to each cardinal neighbour.
    world[row][col] -= 4;
    dropSandOn(world, row - 1, col);
    dropSandOn(world, row + 1, col);
    dropSandOn(world, row, col - 1);
    dropSandOn(world, row, col + 1);
}

/* ---- Provided tests ---- */

PROVIDED_TEST("Dropping onto a low cell just increments it") {
    Grid<int> world = {{0, 1, 2},
                       {1, 2, 1},
                       {2, 1, 0}};
    dropSandOn(world, 0, 0);
    EXPECT_EQUAL(world[0][0], 1);
}

PROVIDED_TEST("A single topple spreads to four neighbours") {
    Grid<int> world = {{0, 0, 0},
                       {0, 3, 0},
                       {0, 0, 0}};
    dropSandOn(world, 1, 1);   // center goes 3 -> 4 -> topples
    Grid<int> expected = {{0, 1, 0},
                          {1, 0, 1},
                          {0, 1, 0}};
    EXPECT_EQUAL(world, expected);
}

PROVIDED_TEST("Out-of-bounds drop is a no-op") {
    Grid<int> world = {{0, 0},
                       {0, 0}};
    dropSandOn(world, 5, 5);
    Grid<int> expected = {{0, 0},
                          {0, 0}};
    EXPECT_EQUAL(world, expected);
}

PROVIDED_TEST("Chained topples conserve/lose grains at the edges only") {
    // Fully saturated 3x3 (all 3s); one drop in the center sets off a cascade.
    Grid<int> world = {{3, 3, 3},
                       {3, 3, 3},
                       {3, 3, 3}};
    dropSandOn(world, 1, 1);
    // Known stable result: the center topples once (3+1=4 -> 0, +1 to each
    // edge-midpoint neighbour, which go 3 -> 4 and each topple once more,
    // pushing grains to the corners and losing edge grains off the border).
    Grid<int> expected = {{1, 3, 1},
                          {3, 0, 3},
                          {1, 3, 1}};
    EXPECT_EQUAL(world, expected);
}

/* ---- Student tests ---- */

STUDENT_TEST("Sandpile addition is Abelian: order of drops doesn't matter") {
    Grid<int> a = {{2, 3, 2},
                   {3, 3, 3},
                   {2, 3, 2}};
    Grid<int> b = a;
    // Drop the same multiset of grains in two different orders.
    dropSandOn(a, 0, 0); dropSandOn(a, 1, 1); dropSandOn(a, 2, 2);
    dropSandOn(b, 2, 2); dropSandOn(b, 1, 1); dropSandOn(b, 0, 0);
    EXPECT_EQUAL(a, b);
}
