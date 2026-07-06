/*
 * TopK.h — Assignment 5, Part Four: Streaming Top-k.
 */
#ifndef _topk_h
#define _topk_h

#include <istream>
#include "DataPoint.h"
#include "vector.h"

/*
 * Reads DataPoints from a stream one at a time and returns the k with the
 * highest weight, in DESCENDING order of weight. If the stream has fewer than
 * k elements, returns them all. Uses only O(k) space (never holds the whole
 * stream) and runs in O(n log k) time, where n is the number of elements.
 */
Vector<DataPoint> topK(std::istream& stream, int k);

#endif // _topk_h
