/*
 * Sierpinski.cpp — Assignment 3, Part One: the Sierpinski triangle
 * ----------------------------------------------------------------
 * Draws a Sierpinski triangle of a given order recursively. An order-0
 * triangle is a single filled triangle. An order-n triangle is three
 * order-(n-1) triangles, each half the size, placed at the three corners of
 * the whole (the central quarter is left empty).
 *
 * The original assignment renders each base triangle with GWindow via the
 * provided drawTriangle() helper. That Qt window is unavailable in this
 * headless build, so drawTriangle() here appends the triangle's three
 * vertices to a list. drawSierpinskiTriangle() returns that list — i.e. the
 * exact set of filled triangles the GUI would paint — which lets the
 * recursion be verified precisely (correct count 3^order, correct geometry).
 */
#include <cmath>
#include "vector.h"
#include "SimpleTest.h"
using namespace std;

/* One filled base triangle, by its three corner points. */
struct Triangle {
    double x0, y0, x1, y1, x2, y2;
};

/* Headless stand-in for GWindow::drawTriangle: record the triangle. */
static void drawTriangle(Vector<Triangle>& out,
                         double x0, double y0, double x1, double y1,
                         double x2, double y2) {
    out.add(Triangle{x0, y0, x1, y1, x2, y2});
}

/*
 * Recursively records the triangles of an order-`order` Sierpinski triangle
 * whose three outer corners are (x0,y0), (x1,y1), (x2,y2). Returns the list
 * of filled triangles drawn (in the production build this is void + paints).
 */
void drawSierpinskiTriangle(Vector<Triangle>& out,
                            double x0, double y0, double x1, double y1,
                            double x2, double y2, int order) {
    if (order < 0) error("drawSierpinskiTriangle: order cannot be negative");
    if (order == 0) {
        drawTriangle(out, x0, y0, x1, y1, x2, y2);
        return;
    }
    // Midpoints of the three edges.
    double m01x = (x0 + x1) / 2, m01y = (y0 + y1) / 2;
    double m02x = (x0 + x2) / 2, m02y = (y0 + y2) / 2;
    double m12x = (x1 + x2) / 2, m12y = (y1 + y2) / 2;

    // Three corner sub-triangles; the central one is intentionally omitted.
    drawSierpinskiTriangle(out, x0, y0, m01x, m01y, m02x, m02y, order - 1);
    drawSierpinskiTriangle(out, m01x, m01y, x1, y1, m12x, m12y, order - 1);
    drawSierpinskiTriangle(out, m02x, m02y, m12x, m12y, x2, y2, order - 1);
}

/* Convenience overload returning a fresh list. */
Vector<Triangle> sierpinskiTriangles(double x0, double y0, double x1, double y1,
                                     double x2, double y2, int order) {
    Vector<Triangle> out;
    drawSierpinskiTriangle(out, x0, y0, x1, y1, x2, y2, order);
    return out;
}

/* ---- Provided tests ---- */

PROVIDED_TEST("Order 0 draws exactly one triangle, unchanged") {
    Vector<Triangle> t = sierpinskiTriangles(0, 0, 100, 0, 50, 100, 0);
    EXPECT_EQUAL(t.size(), 1);
    EXPECT_EQUAL(t[0].x0, 0);
    EXPECT_EQUAL(t[0].x1, 100);
    EXPECT_EQUAL(t[0].y2, 100);
}

PROVIDED_TEST("Triangle count is 3^order") {
    EXPECT_EQUAL(sierpinskiTriangles(0, 0, 1, 0, 0, 1, 1).size(), 3);
    EXPECT_EQUAL(sierpinskiTriangles(0, 0, 1, 0, 0, 1, 2).size(), 9);
    EXPECT_EQUAL(sierpinskiTriangles(0, 0, 1, 0, 0, 1, 5).size(), 243);
}

PROVIDED_TEST("Order 1 places three half-size triangles at the corners") {
    Vector<Triangle> t = sierpinskiTriangles(0, 0, 2, 0, 0, 2, 1);
    EXPECT_EQUAL(t.size(), 3);
    // First sub-triangle uses corner (0,0) and the two adjacent midpoints.
    EXPECT_EQUAL(t[0].x0, 0);  EXPECT_EQUAL(t[0].y0, 0);
    EXPECT_EQUAL(t[0].x1, 1);  EXPECT_EQUAL(t[0].y1, 0);   // midpoint of (0,0)-(2,0)
    EXPECT_EQUAL(t[0].x2, 0);  EXPECT_EQUAL(t[0].y2, 1);   // midpoint of (0,0)-(0,2)
}

PROVIDED_TEST("Negative order reports an error") {
    Vector<Triangle> out;
    EXPECT_ERROR(drawSierpinskiTriangle(out, 0, 0, 1, 0, 0, 1, -1));
}

/* ---- Student tests ---- */

STUDENT_TEST("All recorded triangles lie within the outer triangle's bbox") {
    Vector<Triangle> t = sierpinskiTriangles(0, 0, 8, 0, 0, 8, 3);
    for (const Triangle& tri : t) {
        for (double x : {tri.x0, tri.x1, tri.x2}) { EXPECT(x >= 0 && x <= 8); }
        for (double y : {tri.y0, tri.y1, tri.y2}) { EXPECT(y >= 0 && y <= 8); }
    }
}
