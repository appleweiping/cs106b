/*
 * PlayingFair.cpp — Assignment 1, Part Three: "Playing Fair"
 * ----------------------------------------------------------
 * A pair of mutually recursive functions that build the "fair" turn-taking
 * (Thue-Morse) sequences:
 *
 *   A-sequence of order 0 = "A"          B-sequence of order 0 = "B"
 *   A-sequence of order n = A(n-1) + B(n-1)
 *   B-sequence of order n = B(n-1) + A(n-1)
 *
 * so the order-3 A-sequence is "ABBABAAB", as in the handout. Negative
 * orders are an error().
 */
#include <string>
#include "error.h"
#include "SimpleTest.h"
using namespace std;

string aSequenceOfOrder(int n);
string bSequenceOfOrder(int n);

string aSequenceOfOrder(int n) {
    if (n < 0) error("aSequenceOfOrder: order cannot be negative");
    if (n == 0) return "A";
    return aSequenceOfOrder(n - 1) + bSequenceOfOrder(n - 1);
}

string bSequenceOfOrder(int n) {
    if (n < 0) error("bSequenceOfOrder: order cannot be negative");
    if (n == 0) return "B";
    return bSequenceOfOrder(n - 1) + aSequenceOfOrder(n - 1);
}

/* ---- Provided tests ---- */

PROVIDED_TEST("Order 0 base cases") {
    EXPECT_EQUAL(aSequenceOfOrder(0), "A");
    EXPECT_EQUAL(bSequenceOfOrder(0), "B");
}

PROVIDED_TEST("Small orders match the handout") {
    EXPECT_EQUAL(aSequenceOfOrder(1), "AB");
    EXPECT_EQUAL(bSequenceOfOrder(1), "BA");
    EXPECT_EQUAL(aSequenceOfOrder(2), "ABBA");
    EXPECT_EQUAL(aSequenceOfOrder(3), "ABBABAAB");
}

PROVIDED_TEST("A and B are always the same length and mirror images") {
    for (int n = 0; n <= 6; n++) {
        string a = aSequenceOfOrder(n);
        string b = bSequenceOfOrder(n);
        EXPECT_EQUAL(a.length(), b.length());
        EXPECT_EQUAL((int)a.length(), 1 << n);   // length is 2^n
    }
}

PROVIDED_TEST("Negative order reports an error") {
    EXPECT_ERROR(aSequenceOfOrder(-1));
    EXPECT_ERROR(bSequenceOfOrder(-5));
}

/* ---- Student tests ---- */

STUDENT_TEST("Swapping A<->B in the A-sequence yields the B-sequence") {
    for (int n = 0; n <= 5; n++) {
        string a = aSequenceOfOrder(n);
        string swapped = a;
        for (char& c : swapped) c = (c == 'A') ? 'B' : 'A';
        EXPECT_EQUAL(swapped, bSequenceOfOrder(n));
    }
}
