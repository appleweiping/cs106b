/*
 * hashmap.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * -----------------------------------------------------------------------
 * A HashMap<K, V> with the CS106B interface (put, get, containsKey, remove,
 * keys, values, operator[]) backed by std::unordered_map. Iteration order is
 * unspecified, matching Stanford's HashMap. Clean-room re-implementation.
 */
#ifndef _stanford_hashmap_h
#define _stanford_hashmap_h

#include <unordered_map>
#include "error.h"
#include "vector.h"

template <typename KeyType, typename ValueType>
class HashMap {
public:
    HashMap() = default;

    void put(const KeyType& key, const ValueType& value) { _elements[key] = value; }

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

    ValueType& operator[](const KeyType& key) { return _elements[key]; }

    Vector<KeyType> keys() const {
        Vector<KeyType> result;
        for (const auto& p : _elements) result.add(p.first);
        return result;
    }
    Vector<ValueType> values() const {
        Vector<ValueType> result;
        for (const auto& p : _elements) result.add(p.second);
        return result;
    }

    class const_iterator {
    public:
        using Inner = typename std::unordered_map<KeyType, ValueType>::const_iterator;
        explicit const_iterator(Inner it) : _it(it) {}
        const KeyType& operator*() const { return _it->first; }
        const_iterator& operator++() { ++_it; return *this; }
        bool operator!=(const const_iterator& o) const { return _it != o._it; }
    private:
        Inner _it;
    };
    const_iterator begin() const { return const_iterator(_elements.begin()); }
    const_iterator end() const { return const_iterator(_elements.end()); }

private:
    std::unordered_map<KeyType, ValueType> _elements;
};

#endif // _stanford_hashmap_h
