/*
 * gridlocation.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * ----------------------------------------------------------------------------
 * GridLocation is a simple (row, col) pair with the comparison, hashing and
 * streaming operators CS106B assignments expect. GridLocationRange lets you
 * write range-based for loops over a rectangular block of locations.
 * Clean-room re-implementation.
 */
#ifndef _stanford_gridlocation_h
#define _stanford_gridlocation_h

#include <functional>
#include <ostream>
#include <tuple>

struct GridLocation {
    int row = 0;
    int col = 0;

    GridLocation() = default;
    GridLocation(int r, int c) : row(r), col(c) {}
};

inline bool operator==(const GridLocation& a, const GridLocation& b) {
    return a.row == b.row && a.col == b.col;
}
inline bool operator!=(const GridLocation& a, const GridLocation& b) {
    return !(a == b);
}
/* Ordering so GridLocation works as a key in Set/Map (row-major order). */
inline bool operator<(const GridLocation& a, const GridLocation& b) {
    return std::tie(a.row, a.col) < std::tie(b.row, b.col);
}
inline bool operator>(const GridLocation& a, const GridLocation& b)  { return b < a; }
inline bool operator<=(const GridLocation& a, const GridLocation& b) { return !(b < a); }
inline bool operator>=(const GridLocation& a, const GridLocation& b) { return !(a < b); }

inline std::ostream& operator<<(std::ostream& out, const GridLocation& loc) {
    return out << "r" << loc.row << "c" << loc.col;
}

namespace std {
    template <>
    struct hash<GridLocation> {
        std::size_t operator()(const GridLocation& loc) const {
            return std::hash<long long>()((static_cast<long long>(loc.row) << 32) ^
                                          static_cast<unsigned int>(loc.col));
        }
    };
}

#endif // _stanford_gridlocation_h
