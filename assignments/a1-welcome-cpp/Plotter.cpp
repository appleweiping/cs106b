/*
 * Plotter.cpp — Assignment 1, Part Five: "Plotter"
 * ------------------------------------------------
 * A tiny turtle-graphics interpreter. It reads drawing commands from an
 * istream and maintains pen state (up/down, position, colour, width). When
 * the pen is DOWN, movement commands draw a line segment from the old
 * position to the new one.
 *
 * Commands (case-insensitive):
 *   PenUp                       lift the pen (movement draws nothing)
 *   PenDown                     lower the pen (movement draws)
 *   PenColor <color>            set the pen colour
 *   PenWidth <width>            set the pen width
 *   MoveAbs <x> <y>             move to absolute (x, y)
 *   MoveRel <dx> <dy>           move by (dx, dy)
 *
 * The GRAPHICAL half of the original assignment renders each segment with
 * GWindow::drawLine into a Qt window. That window is not available in this
 * headless build, so drawLine() here records the exact segment (its
 * endpoints, colour and width) instead of painting it. The parsing / pen /
 * geometry logic — the actual programming content of the task — is fully
 * exercised, and the recorded segment list is what the GUI would draw.
 */
#include <istream>
#include <ostream>
#include <sstream>
#include <string>
#include "strlib.h"
#include "vector.h"
#include "SimpleTest.h"
using namespace std;

/* A single drawn line segment, as it would be handed to GWindow::drawLine. */
struct PlotterLine {
    double x0, y0, x1, y1;
    string color;
    double width;

    bool operator==(const PlotterLine& o) const {
        return x0 == o.x0 && y0 == o.y0 && x1 == o.x1 && y1 == o.y1 &&
               color == o.color && width == o.width;
    }
};

/* Streamable so EXPECT_EQUAL can print a readable diff. */
static ostream& operator<<(ostream& out, const PlotterLine& l) {
    return out << "Line(" << l.x0 << "," << l.y0 << " -> " << l.x1 << "," << l.y1
               << " " << l.color << " w=" << l.width << ")";
}

/* Pen state carried through the script. */
struct PenState {
    bool down = false;
    double x = 0, y = 0;
    string color = "black";
    double width = 1;
};

/* In a Qt build this would call window.drawLine(...). Headless: record it. */
static void drawLine(Vector<PlotterLine>& out, const PenState& pen,
                     double x1, double y1) {
    out.add(PlotterLine{pen.x, pen.y, x1, y1, pen.color, pen.width});
}

/*
 * Runs the plotter script, returning the list of line segments drawn. The
 * production version returns void and paints to a GWindow; returning the
 * segment list makes the identical logic testable on the console.
 */
Vector<PlotterLine> runPlotterScript(istream& script) {
    Vector<PlotterLine> lines;
    PenState pen;

    string line;
    while (getline(script, line)) {
        line = trim(line);
        if (line.empty()) continue;

        istringstream ss(line);
        string cmd;
        ss >> cmd;
        cmd = toLowerCase(cmd);

        if (cmd == "penup") {
            pen.down = false;
        } else if (cmd == "pendown") {
            pen.down = true;
        } else if (cmd == "pencolor") {
            string color;
            ss >> color;
            pen.color = color;
        } else if (cmd == "penwidth") {
            double w;
            ss >> w;
            pen.width = w;
        } else if (cmd == "moveabs") {
            double x, y;
            ss >> x >> y;
            if (pen.down) drawLine(lines, pen, x, y);
            pen.x = x;
            pen.y = y;
        } else if (cmd == "moverel") {
            double dx, dy;
            ss >> dx >> dy;
            double nx = pen.x + dx, ny = pen.y + dy;
            if (pen.down) drawLine(lines, pen, nx, ny);
            pen.x = nx;
            pen.y = ny;
        }
        // Unknown commands are silently ignored, as in the reference.
    }
    return lines;
}

/* ---- Provided tests ---- */

PROVIDED_TEST("Pen-up movement draws nothing") {
    istringstream script("PenUp\nMoveAbs 0.5 0.5\nMoveRel 0.1 0.1\n");
    Vector<PlotterLine> lines = runPlotterScript(script);
    EXPECT_EQUAL(lines.size(), 0);
}

PROVIDED_TEST("Pen-down absolute move draws one segment from origin") {
    istringstream script("PenDown\nMoveAbs 1 1\n");
    Vector<PlotterLine> lines = runPlotterScript(script);
    EXPECT_EQUAL(lines.size(), 1);
    EXPECT_EQUAL(lines[0], (PlotterLine{0, 0, 1, 1, "black", 1}));
}

PROVIDED_TEST("Color and width apply to subsequent segments") {
    istringstream script(
        "PenColor red\nPenWidth 3\nPenDown\nMoveRel 0.5 0\nMoveRel 0 0.5\n");
    Vector<PlotterLine> lines = runPlotterScript(script);
    EXPECT_EQUAL(lines.size(), 2);
    EXPECT_EQUAL(lines[0], (PlotterLine{0, 0, 0.5, 0, "red", 3}));
    EXPECT_EQUAL(lines[1], (PlotterLine{0.5, 0, 0.5, 0.5, "red", 3}));
}

/* ---- Student tests ---- */

STUDENT_TEST("Pen can be raised and lowered mid-script") {
    istringstream script(
        "PenDown\nMoveAbs 1 0\nPenUp\nMoveAbs 1 1\nPenDown\nMoveAbs 0 1\n");
    Vector<PlotterLine> lines = runPlotterScript(script);
    // First segment (0,0)->(1,0); the raised move is skipped; then (1,1)->(0,1).
    EXPECT_EQUAL(lines.size(), 2);
    EXPECT_EQUAL(lines[0], (PlotterLine{0, 0, 1, 0, "black", 1}));
    EXPECT_EQUAL(lines[1], (PlotterLine{1, 1, 0, 1, "black", 1}));
}

STUDENT_TEST("Commands are case-insensitive and whitespace-tolerant") {
    istringstream script("  pEnDoWn  \n   MOVEABS   2   3  \n");
    Vector<PlotterLine> lines = runPlotterScript(script);
    EXPECT_EQUAL(lines.size(), 1);
    EXPECT_EQUAL(lines[0], (PlotterLine{0, 0, 2, 3, "black", 1}));
}
