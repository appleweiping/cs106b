/*
 * HeapPQueue.cpp — array-backed binary min-heap over DataPoints.
 * See HeapPQueue.h for the interface and the 1-indexed layout invariant.
 */
#include "HeapPQueue.h"
#include <iostream>
#include "error.h"
using namespace std;

/* Start small; the array doubles on demand. Slot 0 is a reserved sentinel so
 * the 1-indexed parent/child arithmetic works out. */
static const int kInitialCapacity = 8;

HeapPQueue::HeapPQueue() {
    _capacity = kInitialCapacity;
    _elems = new DataPoint[_capacity];   // slot 0 unused
    _count = 0;
}

HeapPQueue::~HeapPQueue() {
    delete[] _elems;
}

bool HeapPQueue::isEmpty() const { return _count == 0; }
int  HeapPQueue::size()    const { return _count; }

void HeapPQueue::swap(int i, int j) {
    DataPoint tmp = _elems[i];
    _elems[i] = _elems[j];
    _elems[j] = tmp;
}

/* Doubles the backing array, copying the live elements over. This is the whole
 * point of "do your own memory management": allocate, copy, free the old. */
void HeapPQueue::grow() {
    int newCapacity = _capacity * 2;
    DataPoint* bigger = new DataPoint[newCapacity];
    for (int i = 1; i <= _count; i++) bigger[i] = _elems[i];
    delete[] _elems;
    _elems = bigger;
    _capacity = newCapacity;
}

/* Bubble-up: while the node is lighter than its parent, swap upward. */
void HeapPQueue::bubbleUp(int index) {
    while (index > 1 && _elems[index].weight < _elems[index / 2].weight) {
        swap(index, index / 2);
        index /= 2;
    }
}

/* Bubble-down: while the node is heavier than its lightest child, swap down. */
void HeapPQueue::bubbleDown(int index) {
    while (true) {
        int left = 2 * index, right = 2 * index + 1, smallest = index;
        if (left  <= _count && _elems[left].weight  < _elems[smallest].weight) smallest = left;
        if (right <= _count && _elems[right].weight < _elems[smallest].weight) smallest = right;
        if (smallest == index) break;
        swap(index, smallest);
        index = smallest;
    }
}

void HeapPQueue::enqueue(const DataPoint& data) {
    // +1 for the new element; +1 because slot 0 is the sentinel.
    if (_count + 1 >= _capacity) grow();
    _count++;
    _elems[_count] = data;
    bubbleUp(_count);
}

DataPoint HeapPQueue::peek() const {
    if (isEmpty()) error("HeapPQueue::peek: queue is empty");
    return _elems[1];
}

DataPoint HeapPQueue::dequeue() {
    if (isEmpty()) error("HeapPQueue::dequeue: queue is empty");
    DataPoint result = _elems[1];
    _elems[1] = _elems[_count];   // move last element to the root
    _count--;
    bubbleDown(1);                // restore the heap property
    return result;
}

void HeapPQueue::printDebugInfo() const {
    cout << "HeapPQueue (count=" << _count << ", capacity=" << _capacity << "): [";
    for (int i = 1; i <= _count; i++) {
        if (i > 1) cout << ", ";
        cout << _elems[i];
    }
    cout << "]" << endl;
}
