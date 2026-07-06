/*
 * Combine.cpp — Assignment 5, Part One: Combine.
 * ----------------------------------------------
 * Merge k already-sorted sequences into one sorted sequence in O(n log k).
 *
 * The trick is the same as mergesort's merge phase. Rather than concatenating
 * everything and re-sorting from scratch (which throws away the fact that the
 * inputs are already sorted and costs O(n log n)), we recursively split the k
 * lists into two groups, combine each group, and merge the two combined
 * results. Each of the n elements passes through O(log k) merge levels, giving
 * O(n log k) total.
 */
#include "Combine.h"
using namespace std;

/*
 * Two-way merge of two sequences already sorted by weight. We walk both with
 * index cursors (never removing from the front of a Vector, which would be
 * O(n) per removal and blow up the runtime).
 */
static Vector<DataPoint> mergeTwo(const Vector<DataPoint>& a,
                                  const Vector<DataPoint>& b) {
    Vector<DataPoint> result;
    int i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i].weight <= b[j].weight) result.add(a[i++]);
        else                           result.add(b[j++]);
    }
    while (i < a.size()) result.add(a[i++]);
    while (j < b.size()) result.add(b[j++]);
    return result;
}

/* Combines lists[lo .. hi) (a half-open range of sequence indices). */
static Vector<DataPoint> combineRange(const Vector<Vector<DataPoint>>& lists,
                                      int lo, int hi) {
    int k = hi - lo;
    if (k == 0) return {};          // no sequences -> empty result
    if (k == 1) return lists[lo];   // one sequence is already sorted

    int mid = lo + k / 2;
    Vector<DataPoint> left  = combineRange(lists, lo, mid);
    Vector<DataPoint> right = combineRange(lists, mid, hi);
    return mergeTwo(left, right);
}

Vector<DataPoint> combine(const Vector<Vector<DataPoint>>& dataPoints) {
    return combineRange(dataPoints, 0, dataPoints.size());
}
