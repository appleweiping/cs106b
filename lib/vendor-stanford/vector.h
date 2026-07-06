/*
 * vector.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * ----------------------------------------------------------------------
 * A Vector<T> that mirrors the public interface CS106B assignments use:
 * add, get, set, insert, remove, subList, sort, isEmpty, size, indexed
 * access, range-based for, +, +=, and the {a, b, c} initializer syntax.
 *
 * Backed by std::vector<T>. Bounds are checked and violations raise
 * error() the same way the real library does. Clean-room re-implementation.
 */
#ifndef _stanford_vector_h
#define _stanford_vector_h

#include <algorithm>
#include <initializer_list>
#include <ostream>
#include <sstream>
#include <vector>
#include "error.h"

template <typename ValueType>
class Vector {
public:
    Vector() = default;

    /* Vector of n copies of value (value defaults to a value-initialized T). */
    explicit Vector(int n, ValueType value = ValueType()) {
        if (n < 0) error("Vector::constructor: n cannot be negative");
        _elements.assign(static_cast<std::size_t>(n), value);
    }

    /* Enables Vector<int> v = {1, 2, 3}; */
    Vector(std::initializer_list<ValueType> list) : _elements(list) {}

    void add(const ValueType& value) { _elements.push_back(value); }
    void push_back(const ValueType& value) { _elements.push_back(value); }

    void clear() { _elements.clear(); }

    const ValueType& get(int index) const {
        checkIndex(index, 0, size() - 1, "get");
        return _elements[static_cast<std::size_t>(index)];
    }

    void set(int index, const ValueType& value) {
        checkIndex(index, 0, size() - 1, "set");
        _elements[static_cast<std::size_t>(index)] = value;
    }

    void insert(int index, const ValueType& value) {
        checkIndex(index, 0, size(), "insert");
        _elements.insert(_elements.begin() + index, value);
    }

    void remove(int index) {
        checkIndex(index, 0, size() - 1, "remove");
        _elements.erase(_elements.begin() + index);
    }

    bool isEmpty() const { return _elements.empty(); }
    int size() const { return static_cast<int>(_elements.size()); }

    bool contains(const ValueType& value) const {
        return std::find(_elements.begin(), _elements.end(), value) != _elements.end();
    }

    int indexOf(const ValueType& value) const {
        auto it = std::find(_elements.begin(), _elements.end(), value);
        return it == _elements.end() ? -1 : static_cast<int>(it - _elements.begin());
    }

    /* Sorts ascending using operator<. */
    void sort() { std::sort(_elements.begin(), _elements.end()); }

    /* Sorts using a custom comparator cmp(a, b) -> a should come before b. */
    template <typename Compare>
    void sort(Compare cmp) { std::sort(_elements.begin(), _elements.end(), cmp); }

    /* Returns elements [start, start+length). length defaults to "the rest". */
    Vector subList(int start, int length) const {
        if (start < 0 || length < 0 || start + length > size()) {
            error("Vector::subList: sublist [" + std::to_string(start) + ", " +
                  std::to_string(start + length) + ") out of bounds");
        }
        Vector result;
        for (int i = start; i < start + length; i++) result.add(get(i));
        return result;
    }
    Vector subList(int start) const { return subList(start, size() - start); }

    ValueType& operator[](int index) {
        checkIndex(index, 0, size() - 1, "operator[]");
        return _elements[static_cast<std::size_t>(index)];
    }
    const ValueType& operator[](int index) const {
        checkIndex(index, 0, size() - 1, "operator[]");
        return _elements[static_cast<std::size_t>(index)];
    }

    Vector operator+(const Vector& other) const {
        Vector result = *this;
        for (const auto& v : other._elements) result.add(v);
        return result;
    }
    Vector& operator+=(const Vector& other) {
        for (const auto& v : other._elements) add(v);
        return *this;
    }
    Vector& operator+=(const ValueType& value) { add(value); return *this; }

    bool operator==(const Vector& other) const { return _elements == other._elements; }
    bool operator!=(const Vector& other) const { return _elements != other._elements; }

    /* STL-style iteration so range-based for loops work. */
    using iterator = typename std::vector<ValueType>::iterator;
    using const_iterator = typename std::vector<ValueType>::const_iterator;
    iterator begin() { return _elements.begin(); }
    iterator end() { return _elements.end(); }
    const_iterator begin() const { return _elements.begin(); }
    const_iterator end() const { return _elements.end(); }

private:
    std::vector<ValueType> _elements;

    void checkIndex(int index, int min, int max, const char* op) const {
        if (index < min || index > max) {
            error(std::string("Vector::") + op + ": index " + std::to_string(index) +
                  " is outside of valid range [" + std::to_string(min) + ", " +
                  std::to_string(max) + "]");
        }
    }
};

template <typename ValueType>
std::ostream& operator<<(std::ostream& out, const Vector<ValueType>& vec) {
    out << "{";
    for (int i = 0; i < vec.size(); i++) {
        if (i > 0) out << ", ";
        out << vec[i];
    }
    return out << "}";
}

#endif // _stanford_vector_h
