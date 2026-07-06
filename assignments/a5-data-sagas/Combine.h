/*
 * Combine.h — Assignment 5, Part One: Combine.
 */
#ifndef _combine_h
#define _combine_h

#include "DataPoint.h"
#include "vector.h"

/*
 * Given k sequences each already sorted (nondecreasing) by weight, returns a
 * single sequence containing all their elements, also sorted by weight. Runs
 * in O(n log k) time, where n is the total number of elements: it follows the
 * merge phase of mergesort, splitting the k lists in half, combining each half
 * recursively, then merging the two results.
 */
Vector<DataPoint> combine(const Vector<Vector<DataPoint>>& dataPoints);

#endif // _combine_h
