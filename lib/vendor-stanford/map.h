/*
 * map.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * -------------------------------------------------------------------
 * A Map<KeyType, ValueType> mirroring the CS106B interface: put, get,
 * containsKey, remove, keys, values, operator[] (auto-inserts), and
 * range-based for over KEYS in sorted order (matching Stanford's
 * tree-backed iteration). Backed by std::map. Clean-room re-implementation.
 */
#ifndef _stanford_map_h
#define _stanford_map_h

#include <map>
#include <ostream>
#include "error.h"
#include "vector.h"

template <typename KeyType, typename ValueType>
class Map {
public:
    Map() = default;

    Map(std::initializer_list<std::pair<const KeyType, ValueType>> list) {
        for (const auto& p : list) _elements[p.first] = p.second;
    }

    void put(const KeyType& key, const ValueType& value) { _elements[key] = value; }

    /* Returns the mapped value, or a default-constructed ValueType if absent
     * (this matches Stanford's Map::get, which never throws on a missing key). */
    const ValueType& get(const KeyType& key) const {
        auto it = _elements.find(key);
        if (it == _elements.end()) {
            static ValueType defaultValue = ValueType();
            defaultValue = ValueType();
            return defaultValue;
        }
        return it->second;
    }

    bool containsKey(const KeyType& key) const {
        return _elements.find(key) != _elements.end();
    }

    void remove(const KeyType& key) { _elements.erase(key); }

    bool isEmpty() const { return _elements.empty(); }
    int size() const { return static_cast<int>(_elements.size()); }
    void clear() { _elements.clear(); }

    /* Auto-inserting subscript, exactly like Stanford's Map. */
    ValueType& operator[](const KeyType& key) { return _elements[key]; }
    const ValueType& operator[](const KeyType& key) const { return get(key); }

    /* Keys in sorted order. */
    Vector<KeyType> keys() const {
        Vector<KeyType> result;
        for (const auto& p : _elements) result.add(p.first);
        return result;
    }

    /* Values in key-sorted order. */
    Vector<ValueType> values() const {
        Vector<ValueType> result;
        for (const auto& p : _elements) result.add(p.second);
        return result;
    }

    bool operator==(const Map& other) const { return _elements == other._elements; }
    bool operator!=(const Map& other) const { return _elements != other._elements; }

    /* Iterating a Map yields its KEYS in sorted order (Stanford semantics). */
    class const_iterator {
    public:
        using Inner = typename std::map<KeyType, ValueType>::const_iterator;
        explicit const_iterator(Inner it) : _it(it) {}
        const KeyType& operator*() const { return _it->first; }
        const_iterator& operator++() { ++_it; return *this; }
        bool operator!=(const const_iterator& o) const { return _it != o._it; }
        bool operator==(const const_iterator& o) const { return _it == o._it; }
    private:
        Inner _it;
    };
    const_iterator begin() const { return const_iterator(_elements.begin()); }
    const_iterator end() const { return const_iterator(_elements.end()); }

private:
    std::map<KeyType, ValueType> _elements;
};

template <typename K, typename V>
std::ostream& operator<<(std::ostream& out, const Map<K, V>& map) {
    out << "{";
    bool first = true;
    for (const K& key : map) {
        if (!first) out << ", ";
        first = false;
        out << key << ":" << map[key];
    }
    return out << "}";
}

#endif // _stanford_map_h
