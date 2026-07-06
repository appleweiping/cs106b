/*
 * Matchmaker.h — shared types + declarations for Assignment 4's matching part.
 */
#ifndef _matchmaker_h
#define _matchmaker_h

#include <ostream>
#include <string>
#include "map.h"
#include "set.h"

/*
 * An unordered pair of people. Construction canonicalises the two names so
 * that Pair("A","B") == Pair("B","A"); this lets pairs be compared and stored
 * in a Set without duplicates.
 */
struct Pair {
    std::string a, b;

    Pair() = default;
    Pair(const std::string& x, const std::string& y) {
        if (x <= y) { a = x; b = y; } else { a = y; b = x; }
    }

    std::string first()  const { return a; }
    std::string second() const { return b; }
};

inline bool operator<(const Pair& p, const Pair& q) {
    if (p.a != q.a) return p.a < q.a;
    return p.b < q.b;
}
inline bool operator==(const Pair& p, const Pair& q) { return p.a == q.a && p.b == q.b; }
inline std::ostream& operator<<(std::ostream& out, const Pair& p) {
    return out << "{" << p.a << ", " << p.b << "}";
}

bool hasPerfectMatching(const Map<std::string, Set<std::string>>& possibleLinks,
                        Set<Pair>& matching);

Set<Pair> maximumWeightMatching(
    const Map<std::string, Map<std::string, int>>& possibleLinks);

#endif // _matchmaker_h
