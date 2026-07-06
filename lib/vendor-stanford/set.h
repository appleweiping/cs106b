/*
 * set.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * -------------------------------------------------------------------
 * A Set<ValueType> mirroring the CS106B interface: add, remove, contains,
 * first, isEmpty, size, set algebra (+, -, *, and their in-place forms),
 * and range-based for in sorted order. Backed by std::set (a balanced
 * tree, matching Stanford's sorted iteration). Clean-room re-implementation.
 */
#ifndef _stanford_set_h
#define _stanford_set_h

#include <initializer_list>
#include <ostream>
#include <set>
#include "error.h"
#include "vector.h"

template <typename ValueType>
class Set {
public:
    Set() = default;
    Set(std::initializer_list<ValueType> list) : _elements(list) {}

    void add(const ValueType& value) { _elements.insert(value); }
    void remove(const ValueType& value) { _elements.erase(value); }
    bool contains(const ValueType& value) const {
        return _elements.find(value) != _elements.end();
    }

    bool isEmpty() const { return _elements.empty(); }
    int size() const { return static_cast<int>(_elements.size()); }
    void clear() { _elements.clear(); }

    /* Smallest element (sorted order). Errors if the set is empty. */
    ValueType first() const {
        if (isEmpty()) error("Set::first: set is empty");
        return *_elements.begin();
    }

    /* True if every element of this set is also in other. */
    bool isSubsetOf(const Set& other) const {
        for (const auto& v : _elements) {
            if (!other.contains(v)) return false;
        }
        return true;
    }

    /* Union. */
    Set operator+(const Set& other) const {
        Set result = *this;
        for (const auto& v : other._elements) result.add(v);
        return result;
    }
    Set operator+(const ValueType& value) const {
        Set result = *this;
        result.add(value);
        return result;
    }
    /* Difference. */
    Set operator-(const Set& other) const {
        Set result;
        for (const auto& v : _elements) {
            if (!other.contains(v)) result.add(v);
        }
        return result;
    }
    Set operator-(const ValueType& value) const {
        Set result = *this;
        result.remove(value);
        return result;
    }
    /* Intersection. */
    Set operator*(const Set& other) const {
        Set result;
        for (const auto& v : _elements) {
            if (other.contains(v)) result.add(v);
        }
        return result;
    }

    Set& operator+=(const Set& other) { *this = *this + other; return *this; }
    Set& operator+=(const ValueType& value) { add(value); return *this; }
    Set& operator-=(const Set& other) { *this = *this - other; return *this; }
    Set& operator-=(const ValueType& value) { remove(value); return *this; }
    Set& operator*=(const Set& other) { *this = *this * other; return *this; }

    bool operator==(const Set& other) const { return _elements == other._elements; }
    bool operator!=(const Set& other) const { return _elements != other._elements; }

    using const_iterator = typename std::set<ValueType>::const_iterator;
    const_iterator begin() const { return _elements.begin(); }
    const_iterator end() const { return _elements.end(); }

private:
    std::set<ValueType> _elements;
};

template <typename ValueType>
std::ostream& operator<<(std::ostream& out, const Set<ValueType>& set) {
    out << "{";
    bool first = true;
    for (const auto& v : set) {
        if (!first) out << ", ";
        first = false;
        out << v;
    }
    return out << "}";
}

#endif // _stanford_set_h
