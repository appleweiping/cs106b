/*
 * DataPoint.h — the shared value type for Assignment 5: Data Sagas.
 * ----------------------------------------------------------------
 * A DataPoint is a (name, weight) pair. Sequences of data points are kept
 * sorted by weight; ties may be broken arbitrarily. This mirrors the
 * Demos/DataPoint.h type distributed with the Stanford starter code.
 */
#ifndef _datapoint_h
#define _datapoint_h

#include <istream>
#include <ostream>
#include <string>

struct DataPoint {
    std::string name;   // name of this data point; varies by application
    int weight = 0;     // "weight" of this data point; points are sorted by weight
};

inline bool operator==(const DataPoint& a, const DataPoint& b) {
    return a.name == b.name && a.weight == b.weight;
}
inline bool operator!=(const DataPoint& a, const DataPoint& b) { return !(a == b); }

/* A total order so DataPoints can live in ordered collections / be sorted.
 * Primary key is weight; name is a tiebreaker so the order is deterministic. */
inline bool operator<(const DataPoint& a, const DataPoint& b) {
    if (a.weight != b.weight) return a.weight < b.weight;
    return a.name < b.name;
}
inline bool operator>(const DataPoint& a, const DataPoint& b)  { return b < a; }
inline bool operator<=(const DataPoint& a, const DataPoint& b) { return !(b < a); }
inline bool operator>=(const DataPoint& a, const DataPoint& b) { return !(a < b); }

inline std::ostream& operator<<(std::ostream& out, const DataPoint& pt) {
    return out << "{ \"" << pt.name << "\", " << pt.weight << " }";
}

/* Lets an istream be read one DataPoint at a time with `in >> pt`, matching
 * the streaming interface topK() is written against. The on-disk/text format
 * is:  <weight> <name-with-no-spaces>  per whitespace-separated record. */
inline std::istream& operator>>(std::istream& in, DataPoint& pt) {
    int weight;
    std::string name;
    if (in >> weight >> name) {
        pt.weight = weight;
        pt.name = name;
    }
    return in;
}

#endif // _datapoint_h
