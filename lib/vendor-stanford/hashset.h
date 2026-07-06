/*
 * hashset.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * -----------------------------------------------------------------------
 * A HashSet<T> with the CS106B interface (add, remove, contains, isEmpty,
 * size) backed by std::unordered_set. Clean-room re-implementation.
 */
#ifndef _stanford_hashset_h
#define _stanford_hashset_h

#include <unordered_set>
#include "vector.h"

template <typename ValueType>
class HashSet {
public:
    HashSet() = default;
    HashSet(std::initializer_list<ValueType> list) : _elements(list) {}

    void add(const ValueType& value) { _elements.insert(value); }
    void remove(const ValueType& value) { _elements.erase(value); }
    bool contains(const ValueType& value) const {
        return _elements.find(value) != _elements.end();
    }
    bool isEmpty() const { return _elements.empty(); }
    int size() const { return static_cast<int>(_elements.size()); }
    void clear() { _elements.clear(); }

    using const_iterator = typename std::unordered_set<ValueType>::const_iterator;
    const_iterator begin() const { return _elements.begin(); }
    const_iterator end() const { return _elements.end(); }

private:
    std::unordered_set<ValueType> _elements;
};

#endif // _stanford_hashset_h
