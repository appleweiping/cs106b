/*
 * priorityqueue.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * -----------------------------------------------------------------------------
 * A min-priority queue PriorityQueue<T> mirroring the CS106B interface:
 *   enqueue(value, priority)  -- priority is an explicit double
 *   dequeue()                 -- removes & returns the value with the LOWEST
 *                                priority; ties broken by insertion order (FIFO)
 *   peek(), peekPriority(), isEmpty(), size(), clear()
 *
 * Backed by std::priority_queue with a (priority, sequence) comparator so
 * the FIFO tie-break matches Stanford's documented behaviour. Clean-room
 * re-implementation.
 */
#ifndef _stanford_priorityqueue_h
#define _stanford_priorityqueue_h

#include <cstdint>
#include <ostream>
#include <queue>
#include <vector>
#include "error.h"

template <typename ValueType>
class PriorityQueue {
public:
    PriorityQueue() = default;

    void enqueue(const ValueType& value, double priority) {
        _heap.push(Entry{priority, _seq++, value});
    }

    /* Removes and returns the lowest-priority value (FIFO on ties). */
    ValueType dequeue() {
        if (isEmpty()) error("PriorityQueue::dequeue: queue is empty");
        ValueType value = _heap.top().value;
        _heap.pop();
        return value;
    }

    const ValueType& peek() const {
        if (isEmpty()) error("PriorityQueue::peek: queue is empty");
        return _heap.top().value;
    }

    double peekPriority() const {
        if (isEmpty()) error("PriorityQueue::peekPriority: queue is empty");
        return _heap.top().priority;
    }

    bool isEmpty() const { return _heap.empty(); }
    int size() const { return static_cast<int>(_heap.size()); }
    void clear() { while (!_heap.empty()) _heap.pop(); }

private:
    struct Entry {
        double priority;
        std::uint64_t seq;
        ValueType value;
    };
    /* std::priority_queue is a MAX-heap, so invert: "greater priority in the
     * heap-ordering sense" == "smaller (priority, seq)". */
    struct Compare {
        bool operator()(const Entry& a, const Entry& b) const {
            if (a.priority != b.priority) return a.priority > b.priority;
            return a.seq > b.seq;
        }
    };

    std::priority_queue<Entry, std::vector<Entry>, Compare> _heap;
    std::uint64_t _seq = 0;
};

#endif // _stanford_priorityqueue_h
