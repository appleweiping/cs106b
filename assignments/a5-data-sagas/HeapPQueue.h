/*
 * HeapPQueue.h — Assignment 5, Part Three: Priority Queues and Binary Heaps.
 * -------------------------------------------------------------------------
 * A min-priority queue over DataPoints, implemented from scratch on top of a
 * *manually managed* dynamic array (no std::vector, no Stanford Vector — the
 * assignment requires doing all memory management ourselves). The element of
 * lowest weight is always the one returned by peek()/dequeue().
 *
 * The heap is stored in a 1-indexed array (index 0 is an unused sentinel), so
 * for a node at index i:  parent = i/2,  children = 2i and 2i+1. The backing
 * array grows geometrically as needed, giving amortized O(log n) enqueue and
 * O(log n) dequeue.
 */
#ifndef _heap_pqueue_h
#define _heap_pqueue_h

#include "DataPoint.h"

class HeapPQueue {
public:
    HeapPQueue();
    ~HeapPQueue();

    /* This type manages a raw array, so the compiler-generated copy operations
     * would double-free. Copying isn't needed by this assignment; disable it. */
    HeapPQueue(const HeapPQueue&) = delete;
    HeapPQueue& operator=(const HeapPQueue&) = delete;

    void enqueue(const DataPoint& data);   // insert, then bubble up
    DataPoint dequeue();                    // remove & return lowest-weight
    DataPoint peek() const;                 // lowest-weight, without removing

    bool isEmpty() const;
    int  size() const;

    /* Prints the raw array contents [1..count] for debugging. */
    void printDebugInfo() const;

private:
    DataPoint* _elems;      // 1-indexed backing store; _elems[0] is unused
    int _count;             // number of live elements
    int _capacity;          // allocated slots, including the index-0 sentinel

    void grow();                    // double the backing array
    void bubbleUp(int index);       // restore heap order upward from index
    void bubbleDown(int index);     // restore heap order downward from index
    void swap(int i, int j);
};

#endif // _heap_pqueue_h
