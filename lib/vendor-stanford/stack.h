/*
 * stack.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * ---------------------------------------------------------------------
 * A LIFO Stack<T> mirroring the CS106B interface: push, pop, peek,
 * isEmpty, size, clear. Backed by std::vector. Clean-room re-implementation.
 */
#ifndef _stanford_stack_h
#define _stanford_stack_h

#include <ostream>
#include <vector>
#include "error.h"

template <typename ValueType>
class Stack {
public:
    Stack() = default;

    void push(const ValueType& value) { _elements.push_back(value); }

    ValueType pop() {
        if (isEmpty()) error("Stack::pop: stack is empty");
        ValueType top = _elements.back();
        _elements.pop_back();
        return top;
    }

    const ValueType& peek() const {
        if (isEmpty()) error("Stack::peek: stack is empty");
        return _elements.back();
    }

    bool isEmpty() const { return _elements.empty(); }
    int size() const { return static_cast<int>(_elements.size()); }
    void clear() { _elements.clear(); }

    bool operator==(const Stack& o) const { return _elements == o._elements; }
    bool operator!=(const Stack& o) const { return _elements != o._elements; }

private:
    std::vector<ValueType> _elements;
};

template <typename ValueType>
std::ostream& operator<<(std::ostream& out, const Stack<ValueType>& s) {
    // Print bottom -> top like the Stanford library.
    Stack<ValueType> copy = s;
    std::vector<ValueType> tmp;
    while (!copy.isEmpty()) tmp.push_back(copy.pop());
    out << "{";
    for (std::size_t i = tmp.size(); i-- > 0; ) {
        out << tmp[i];
        if (i > 0) out << ", ";
    }
    return out << "}";
}

#endif // _stanford_stack_h
