/*
 * CombineTests.cpp — tests for Assignment 5 Part One (Combine).
 */
#include "Combine.h"
#include "SimpleTest.h"
using namespace std;

/* Builds a sequence of DataPoints whose names encode their weights. */
static Vector<DataPoint> seq(const Vector<int>& weights) {
    Vector<DataPoint> v;
    for (int w : weights) v.add({ "w" + to_string(w), w });
    return v;
}

/* True iff a sequence is sorted nondecreasing by weight. */
static bool isSortedByWeight(const Vector<DataPoint>& v) {
    for (int i = 1; i < v.size(); i++)
        if (v[i].weight < v[i - 1].weight) return false;
    return true;
}

PROVIDED_TEST("Combining zero sequences yields an empty sequence") {
    Vector<Vector<DataPoint>> none;
    EXPECT_EQUAL(combine(none).size(), 0);
}

PROVIDED_TEST("Combining a single sequence returns it unchanged") {
    Vector<Vector<DataPoint>> one = { seq({1, 4, 9, 16}) };
    Vector<DataPoint> result = combine(one);
    EXPECT_EQUAL(result.size(), 4);
    EXPECT(isSortedByWeight(result));
    EXPECT_EQUAL(result[0].weight, 1);
    EXPECT_EQUAL(result[3].weight, 16);
}

PROVIDED_TEST("Combining empty sequences yields empty") {
    Vector<Vector<DataPoint>> empties = { {}, {}, {} };
    EXPECT_EQUAL(combine(empties).size(), 0);
}

PROVIDED_TEST("Six sorted sequences merge into one sorted run (handout example)") {
    // The handout's own example: k = 6, n = 20.
    Vector<Vector<DataPoint>> lists = {
        seq({3, 8, 10, 11, 13, 16}),
        seq({0, 1, 12}),
        seq({4, 9, 17, 19}),
        seq({7}),
        seq({5, 6, 14, 18}),
        seq({2, 15}),
    };
    Vector<DataPoint> result = combine(lists);
    EXPECT_EQUAL(result.size(), 20);
    EXPECT(isSortedByWeight(result));
    // 0..19 with no gaps, exactly the union of the inputs.
    for (int i = 0; i < 20; i++) EXPECT_EQUAL(result[i].weight, i);
}

PROVIDED_TEST("Duplicate weights across lists are all kept") {
    Vector<Vector<DataPoint>> lists = {
        seq({1, 1, 2}), seq({1, 3}), seq({1, 1}),
    };
    Vector<DataPoint> result = combine(lists);
    EXPECT_EQUAL(result.size(), 7);
    EXPECT(isSortedByWeight(result));
    int ones = 0;
    for (const DataPoint& p : result) if (p.weight == 1) ones++;
    EXPECT_EQUAL(ones, 5);
}

STUDENT_TEST("Uneven list sizes (one giant, several tiny) still merge correctly") {
    Vector<int> big;
    for (int i = 0; i < 1000; i += 2) big.add(i);   // 0,2,4,...,998
    Vector<Vector<DataPoint>> lists = { seq(big), seq({1}), seq({3}), seq({999}) };
    Vector<DataPoint> result = combine(lists);
    EXPECT_EQUAL(result.size(), 503);
    EXPECT(isSortedByWeight(result));
    EXPECT_EQUAL(result[0].weight, 0);
    EXPECT_EQUAL(result[result.size() - 1].weight, 999);
}

STUDENT_TEST("combine runs in O(n log k): doubling k roughly adds a constant slope") {
    // Fixed n, k growing by 4x each step. O(n log k) means near-flat growth.
    for (int k : {4, 16, 64, 256}) {
        int n = 200000;
        int per = n / k;
        Vector<Vector<DataPoint>> lists;
        for (int list = 0; list < k; list++) {
            Vector<DataPoint> s;
            for (int i = 0; i < per; i++) s.add({ "x", list + i * k });  // sorted
            lists.add(s);
        }
        Vector<DataPoint> out;
        TIME_OPERATION(k, out = combine(lists));
        EXPECT_EQUAL(out.size(), per * k);
    }
}
