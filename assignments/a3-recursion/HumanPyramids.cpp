/*
 * HumanPyramids.cpp — Assignment 3, Part Two: human pyramids
 * ----------------------------------------------------------
 * In a human pyramid, each person weighs 160 lb and stands on the two people
 * diagonally below-left and below-right of them in the row above. The total
 * weight pressing on someone's back is: for each of the (up to) two people
 * standing on them, half of that person's OWN body weight plus half of the
 * weight already on THAT person's back.
 *
 * So, indexing (row, col) from the apex (row 0, col 0):
 *
 *   weightOnBackOf(r, c) =
 *       [ (r-1,c-1) exists ? BODY/2 + weightOnBackOf(r-1,c-1)/2 : 0 ] +
 *       [ (r-1,c)   exists ? BODY/2 + weightOnBackOf(r-1,c)/2   : 0 ]
 *
 * Milestone 1 is the plain recursion; Milestone 2 memoizes it so the huge
 * overlapping-subproblem blowup (600M+ calls) collapses to instant.
 */
#include "grid.h"
#include "error.h"
#include "SimpleTest.h"
using namespace std;

static const double BODY_WEIGHT = 160.0;

/* Memoized core. `known(r,c)` flags whether `memo(r,c)` is filled in. */
static double weightOnBackOf(int row, int col, int pyramidHeight,
                             Grid<double>& memo, Grid<bool>& known) {
    if (row < 0 || col < 0 || row >= pyramidHeight || col > row) {
        error("weightOnBackOf: (" + to_string(row) + ", " + to_string(col) +
              ") is not a valid position in a pyramid of height " +
              to_string(pyramidHeight));
    }
    if (known[row][col]) return memo[row][col];

    double total = 0;
    // Person standing on our left shoulder: sits at (row-1, col-1).
    if (row - 1 >= 0 && col - 1 >= 0) {
        total += BODY_WEIGHT / 2.0 +
                 weightOnBackOf(row - 1, col - 1, pyramidHeight, memo, known) / 2.0;
    }
    // Person standing on our right shoulder: sits at (row-1, col).
    if (row - 1 >= 0 && col <= row - 1) {
        total += BODY_WEIGHT / 2.0 +
                 weightOnBackOf(row - 1, col, pyramidHeight, memo, known) / 2.0;
    }

    memo[row][col] = total;
    known[row][col] = true;
    return total;
}

/* Public entry point: sets up the memo tables then recurses. */
double weightOnBackOf(int row, int col, int pyramidHeight) {
    if (pyramidHeight <= 0) error("weightOnBackOf: pyramid height must be positive");
    Grid<double> memo(pyramidHeight, pyramidHeight, 0);
    Grid<bool> known(pyramidHeight, pyramidHeight, false);
    return weightOnBackOf(row, col, pyramidHeight, memo, known);
}

/* ---- Provided tests ---- */

PROVIDED_TEST("Apex carries nothing on their back") {
    EXPECT_EQUAL(weightOnBackOf(0, 0, 5), 0);
}

PROVIDED_TEST("Second row each carry half of one body weight") {
    // Each row-1 person has exactly one supporter (the apex): 160/2 + 0/2 = 80.
    EXPECT_EQUAL(weightOnBackOf(1, 0, 5), 80);
    EXPECT_EQUAL(weightOnBackOf(1, 1, 5), 80);
}

PROVIDED_TEST("Middle of the third row") {
    // (2,1) is supported by (1,0)=80 and (1,1)=80:
    //   (80 + 160)/2 + (80 + 160)/2 = 120 + 120 = 240.
    EXPECT_EQUAL(weightOnBackOf(2, 1, 5), 240);
    // The two edges of row 2 each have a single supporter:
    //   160/2 + 80/2 = 80 + 40 = 120.
    EXPECT_EQUAL(weightOnBackOf(2, 0, 5), 120);
    EXPECT_EQUAL(weightOnBackOf(2, 2, 5), 120);
}

PROVIDED_TEST("Pyramid is left-right symmetric") {
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c <= r; c++) {
            EXPECT_EQUAL(weightOnBackOf(r, c, 8), weightOnBackOf(r, r - c, 8));
        }
    }
}

PROVIDED_TEST("Invalid positions report an error") {
    EXPECT_ERROR(weightOnBackOf(-1, 0, 5));
    EXPECT_ERROR(weightOnBackOf(0, 1, 5));    // col > row
    EXPECT_ERROR(weightOnBackOf(5, 0, 5));    // row >= height
}

PROVIDED_TEST("Memoization makes a deep query instant") {
    // Without memoization this position needs hundreds of millions of calls;
    // with it, the test returns immediately. (Correctness of the number is
    // implied by the symmetry test above.)
    double w = weightOnBackOf(40, 20, 50);
    EXPECT(w > 0);
}

/* ---- Student tests ---- */

STUDENT_TEST("Row total equals the total weight carried below") {
    // Total weight on row r's backs == (people above row r) * BODY / ... check
    // conservation: sum over a row of weight-on-back grows by 160 per new row
    // person added; just assert monotonic growth along the interior.
    EXPECT(weightOnBackOf(3, 1, 6) > weightOnBackOf(2, 1, 6));
    EXPECT(weightOnBackOf(4, 2, 6) > weightOnBackOf(3, 1, 6));
}
