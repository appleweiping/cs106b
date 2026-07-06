/*
 * TopK.cpp — Assignment 5, Part Four: Streaming Top-k.
 * ----------------------------------------------------
 * Find the k highest-weight DataPoints in a (possibly enormous) stream using
 * only O(k) memory. This is a client of HeapPQueue — it treats the priority
 * queue purely through its public interface.
 *
 * Idea: keep a min-heap holding at most k elements — the k best seen so far.
 * For each incoming point:
 *   - if the heap has fewer than k elements, enqueue it;
 *   - otherwise, if the point outweighs the heap's current minimum, evict that
 *     minimum and enqueue the newcomer.
 * The heap's smallest element is always the weakest of the current top-k, so
 * one peek tells us instantly whether a newcomer deserves a slot. Each of the
 * n elements costs O(log k), so the whole pass is O(n log k) with O(k) space.
 *
 * The result must come back in DESCENDING weight order. Draining a min-heap
 * yields ascending order, so we reverse the drained sequence.
 */
#include "TopK.h"
#include "HeapPQueue.h"
using namespace std;

Vector<DataPoint> topK(istream& stream, int k) {
    Vector<DataPoint> result;
    if (k <= 0) return result;

    HeapPQueue heap;   // min-heap of the best <=k points seen so far
    for (DataPoint pt; stream >> pt; ) {
        if (heap.size() < k) {
            heap.enqueue(pt);
        } else if (pt.weight > heap.peek().weight) {
            heap.dequeue();       // drop the current weakest
            heap.enqueue(pt);
        }
    }

    // Drain ascending, then reverse into descending order.
    while (!heap.isEmpty()) result.add(heap.dequeue());
    Vector<DataPoint> descending;
    for (int i = result.size() - 1; i >= 0; i--) descending.add(result[i]);
    return descending;
}
