/*
 * ShiftScheduling.cpp — Assignment 3, Part Four: shift scheduling
 * ---------------------------------------------------------------
 * You are given a set of work shifts, each with a day, a start/end hour, and
 * a monetary value. Choose a subset of shifts that:
 *   - do not overlap in time (two shifts on the same day whose hour ranges
 *     intersect cannot both be chosen), and
 *   - total at most maxHours of work,
 * so as to maximise the sum of the chosen shifts' values.
 *
 * Solved by exhaustive recursive backtracking: pick any shift, then branch on
 * "include it" (if it fits the hour budget and doesn't overlap the choices so
 * far) versus "exclude it", and keep whichever branch yields more value.
 */
#include "set.h"
#include "error.h"
#include "SimpleTest.h"
using namespace std;

/* A single shift. day is 0-6; [startHour, endHour) is a half-open range. */
struct Shift {
    int day;
    int startHour;
    int endHour;
    int value;
};

/* Comparison + streaming so Shift works in a Set and in EXPECT_EQUAL. */
static bool operator<(const Shift& a, const Shift& b) {
    if (a.day != b.day) return a.day < b.day;
    if (a.startHour != b.startHour) return a.startHour < b.startHour;
    if (a.endHour != b.endHour) return a.endHour < b.endHour;
    return a.value < b.value;
}
static bool operator==(const Shift& a, const Shift& b) {
    return a.day == b.day && a.startHour == b.startHour &&
           a.endHour == b.endHour && a.value == b.value;
}
#include <ostream>
static ostream& operator<<(ostream& out, const Shift& s) {
    return out << "Shift(day " << s.day << " " << s.startHour << "-" << s.endHour
               << " $" << s.value << ")";
}

static int lengthOf(const Shift& s) { return s.endHour - s.startHour; }

static bool overlaps(const Shift& a, const Shift& b) {
    return a.day == b.day && a.startHour < b.endHour && b.startHour < a.endHour;
}

/* Total value of a set of shifts. */
static int valueOf(const Set<Shift>& shifts) {
    int total = 0;
    for (const Shift& s : shifts) total += s.value;
    return total;
}

Set<Shift> highestValueScheduleFor(const Set<Shift>& shifts, int maxHours) {
    if (maxHours < 0) error("highestValueScheduleFor: maxHours cannot be negative");
    if (shifts.isEmpty()) return {};

    // Peel off any one shift to branch on.
    Shift s = shifts.first();
    Set<Shift> rest = shifts - s;

    // Branch 1: exclude s.
    Set<Shift> without = highestValueScheduleFor(rest, maxHours);

    // Branch 2: include s, if it fits the hour budget. We may only compare it
    // against the best schedule of the rest that also avoids overlapping s and
    // respects the reduced budget.
    if (lengthOf(s) <= maxHours) {
        // Remove any shift that would conflict with s from consideration.
        Set<Shift> compatible;
        for (const Shift& other : rest) {
            if (!overlaps(s, other)) compatible.add(other);
        }
        Set<Shift> with =
            highestValueScheduleFor(compatible, maxHours - lengthOf(s)) + s;
        if (valueOf(with) >= valueOf(without)) return with;
    }
    return without;
}

/* ---- Provided tests ---- */

PROVIDED_TEST("Empty input yields an empty schedule") {
    EXPECT_EQUAL(highestValueScheduleFor({}, 40).size(), 0);
}

PROVIDED_TEST("Zero hours means no shifts can be taken") {
    Set<Shift> shifts = {{0, 9, 17, 100}};
    EXPECT_EQUAL(highestValueScheduleFor(shifts, 0).size(), 0);
}

PROVIDED_TEST("Picks the single most valuable shift when only one fits") {
    Set<Shift> shifts = {{0, 9, 17, 100},   // 8h, $100
                         {0, 9, 17, 250}};  // 8h, $250, overlaps the first
    Set<Shift> best = highestValueScheduleFor(shifts, 8);
    EXPECT_EQUAL(best.size(), 1);
    EXPECT_EQUAL(valueOf(best), 250);
}

PROVIDED_TEST("Combines non-overlapping shifts within the hour budget") {
    Set<Shift> shifts = {{0, 8, 12, 30},    // Mon morning, 4h
                         {0, 13, 17, 40},   // Mon afternoon, 4h
                         {1, 8, 12, 25}};   // Tue morning, 4h
    // 12-hour budget lets all three fit for $95.
    Set<Shift> best = highestValueScheduleFor(shifts, 12);
    EXPECT_EQUAL(valueOf(best), 95);
    EXPECT_EQUAL(best.size(), 3);
}

PROVIDED_TEST("Respects the hour budget over raw value") {
    Set<Shift> shifts = {{0, 8, 16, 50},    // 8h, $50
                         {1, 8, 16, 50},    // 8h, $50
                         {2, 8, 16, 50}};   // 8h, $50
    // Only 8 hours available -> exactly one shift, $50.
    Set<Shift> best = highestValueScheduleFor(shifts, 8);
    EXPECT_EQUAL(valueOf(best), 50);
    EXPECT_EQUAL(best.size(), 1);
}

PROVIDED_TEST("Negative hours reports an error") {
    EXPECT_ERROR(highestValueScheduleFor({}, -1));
}

/* ---- Student tests ---- */

STUDENT_TEST("Chooses a fewer-but-more-valuable non-overlapping set") {
    Set<Shift> shifts = {{0, 8, 10, 5},     // 2h, $5
                         {0, 8, 16, 100}};  // 8h, $100, overlaps the first
    // With 8h available, the single $100 shift beats the $5 one.
    Set<Shift> best = highestValueScheduleFor(shifts, 8);
    EXPECT_EQUAL(valueOf(best), 100);
}
