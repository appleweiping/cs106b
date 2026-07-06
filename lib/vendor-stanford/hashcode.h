/*
 * hashcode.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * ------------------------------------------------------------------------
 * Provides std::hash specializations for the vendored collection types so
 * they can be used as keys in Map/Set and inside std::unordered_* containers.
 * Clean-room re-implementation.
 */
#ifndef _stanford_hashcode_h
#define _stanford_hashcode_h

#include <cstddef>
#include <functional>

/* Combines an existing seed with the hash of value (boost-style mixer). */
template <typename T>
inline void hashCombine(std::size_t& seed, const T& value) {
    std::hash<T> hasher;
    seed ^= hasher(value) + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
}

#endif // _stanford_hashcode_h
