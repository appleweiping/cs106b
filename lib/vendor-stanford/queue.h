/*
 * queue.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * ---------------------------------------------------------------------
 * A FIFO Queue<T> mirroring the CS106B interface: enqueue, dequeue, peek,
 * isEmpty, size, clear, and range-based for (front -> back). Backed by
 * std::deque. Clean-room re-implementation.
 */
#ifndef _stanford_queue_h
#define _stanford_queue_h

#include <deque>
#include <ostream>
#include "error.h"

template <typename ValueType>
class Queue {
public:
    Queue() = default;
    Queue(std::initializer_list<ValueType> list) {
        for (const auto& v : list) _elements.push_back(v);
    }

    void enqueue(const ValueType& value) { _elements.push_back(value); }

    ValueType dequeue() {
        if (isEmpty()) error("Queue::dequeue: queue is empty");
        ValueType front = _elements.front();
        _elements.pop_front();
        return front;
    }

    const ValueType& peek() const {
        if (isEmpty()) error("Queue::peek: queue is empty");
        return _elements.front();
    }

    bool isEmpty() const { return _elements.empty(); }
    int size() const { return static_cast<int>(_elements.size()); }
    void clear() { _elements.clear(); }

    bool operator==(const Queue& o) const { return _elements == o._elements; }
    bool operator!=(const Queue& o) const { return _elements != o._elements; }

    using const_iterator = typename std::deque<ValueType>::const_iterator;
    const_iterator begin() const { return _elements.begin(); }
    const_iterator end() const { return _elements.end(); }

private:
    std::deque<ValueType> _elements;
};

template <typename ValueType>
std::ostream& operator<<(std::ostream& out, const Queue<ValueType>& q) {
    out << "{";
    bool first = true;
    for (const auto& v : q) {
        if (!first) out << ", ";
        first = false;
        out << v;
    }
    return out << "}";
}

#endif // _stanford_queue_h
