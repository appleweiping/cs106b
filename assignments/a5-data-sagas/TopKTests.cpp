/*
 * TopKTests.cpp — tests for Assignment 5 Part Four (Streaming Top-k).
 */
#include "TopK.h"
#include "SimpleTest.h"
#include <sstream>
using namespace std;

/* Turns "weight name" records into a stream topK can consume. */
static string streamText(const Vector<DataPoint>& pts) {
    ostringstream out;
    for (const DataPoint& p : pts) out << p.weight << " " << p.name << "\n";
    return out.str();
}

static Vector<int> weightsOf(const Vector<DataPoint>& v) {
    Vector<int> w;
    for (const DataPoint& p : v) w.add(p.weight);
    return w;
}

PROVIDED_TEST("Top-0 of any stream is empty") {
    istringstream in("5 a 3 b 9 c");
    EXPECT_EQUAL(topK(in, 0).size(), 0);
}

PROVIDED_TEST("Empty stream yields nothing") {
    istringstream in("");
    EXPECT_EQUAL(topK(in, 5).size(), 0);
}

PROVIDED_TEST("Fewer than k elements returns them all, in descending order") {
    Vector<DataPoint> pts = { {"a", 3}, {"b", 1}, {"c", 5} };
    istringstream in(streamText(pts));
    Vector<DataPoint> result = topK(in, 10);
    EXPECT_EQUAL(result.size(), 3);
    EXPECT_EQUAL(weightsOf(result), Vector<int>({ 5, 3, 1 }));
}

PROVIDED_TEST("Returns the k heaviest, in descending order") {
    Vector<DataPoint> pts;
    for (int i = 1; i <= 20; i++) pts.add({ "n" + to_string(i), i });
    istringstream in(streamText(pts));
    Vector<DataPoint> result = topK(in, 3);
    EXPECT_EQUAL(weightsOf(result), Vector<int>({ 20, 19, 18 }));
}

PROVIDED_TEST("Order of arrival does not matter") {
    // Same multiset, shuffled arrival order -> same top-3.
    Vector<DataPoint> pts = { {"a",7},{"b",2},{"c",9},{"d",4},{"e",9},{"f",1} };
    istringstream in(streamText(pts));
    Vector<DataPoint> result = topK(in, 3);
    EXPECT_EQUAL(weightsOf(result), Vector<int>({ 9, 9, 7 }));
}

STUDENT_TEST("Ties at the cutoff keep exactly k elements") {
    Vector<DataPoint> pts = { {"a",5},{"b",5},{"c",5},{"d",5},{"e",1} };
    istringstream in(streamText(pts));
    Vector<DataPoint> result = topK(in, 2);
    EXPECT_EQUAL(result.size(), 2);
    EXPECT_EQUAL(weightsOf(result), Vector<int>({ 5, 5 }));
}

STUDENT_TEST("topK matches a brute-force sort on a large pseudo-random stream") {
    Vector<DataPoint> pts;
    unsigned seed = 12345;
    for (int i = 0; i < 5000; i++) {
        seed = seed * 1103515245u + 12345u;
        pts.add({ "x", (int)((seed >> 16) % 100000) });
    }
    istringstream in(streamText(pts));
    Vector<DataPoint> got = topK(in, 10);

    Vector<DataPoint> sorted = pts;
    sorted.sort([](const DataPoint& a, const DataPoint& b){ return a.weight > b.weight; });
    Vector<int> expected;
    for (int i = 0; i < 10; i++) expected.add(sorted[i].weight);

    EXPECT_EQUAL(weightsOf(got), expected);
}

STUDENT_TEST("topK runs in O(n log k): near-flat as n grows with fixed k") {
    for (int n : {50000, 100000, 200000, 400000}) {
        ostringstream oss;
        unsigned seed = 7;
        for (int i = 0; i < n; i++) { seed = seed * 1103515245u + 12345u; oss << ((seed >> 16) % 1000000) << " x\n"; }
        string text = oss.str();
        Vector<DataPoint> out;
        istringstream in(text);
        TIME_OPERATION(n, out = topK(in, 100));
        EXPECT_EQUAL(out.size(), 100);
    }
}
