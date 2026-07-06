/*
 * bits.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * --------------------------------------------------------------------
 * The Bit type used by the Huffman assignment: a single binary digit that is
 * either 0 or 1. In the real Stanford library Bit is an enum with streaming
 * support; this clean-room version mirrors the parts the assignment relies on
 * (comparison, use as a value in Queue/Map, and printing).
 */
#ifndef _stanford_bits_h
#define _stanford_bits_h

#include <ostream>

enum Bit { ZERO = 0, ONE = 1 };

inline std::ostream& operator<<(std::ostream& out, Bit b) {
    return out << (b == ONE ? '1' : '0');
}

#endif // _stanford_bits_h
