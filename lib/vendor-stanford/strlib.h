/*
 * strlib.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * ----------------------------------------------------------------------
 * String helpers used across CS106B assignments: case conversion, trim,
 * split/join, startsWith/endsWith, and numeric conversions. Clean-room
 * re-implementation of the small public surface the assignments touch.
 */
#ifndef _stanford_strlib_h
#define _stanford_strlib_h

#include <cctype>
#include <sstream>
#include <string>
#include "error.h"
#include "vector.h"

inline std::string toUpperCase(const std::string& s) {
    std::string result = s;
    for (char& c : result) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return result;
}

inline std::string toLowerCase(const std::string& s) {
    std::string result = s;
    for (char& c : result) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return result;
}

inline std::string charToString(char c) { return std::string(1, c); }

inline std::string trim(const std::string& s) {
    std::size_t start = 0, end = s.size();
    while (start < end && std::isspace(static_cast<unsigned char>(s[start]))) start++;
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) end--;
    return s.substr(start, end - start);
}

inline bool startsWith(const std::string& s, const std::string& prefix) {
    return s.size() >= prefix.size() && s.compare(0, prefix.size(), prefix) == 0;
}
inline bool startsWith(const std::string& s, char prefix) {
    return !s.empty() && s.front() == prefix;
}

inline bool endsWith(const std::string& s, const std::string& suffix) {
    return s.size() >= suffix.size() &&
           s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

inline bool stringContains(const std::string& s, const std::string& sub) {
    return s.find(sub) != std::string::npos;
}

/* Splits on a literal delimiter (which may be multiple characters). */
inline Vector<std::string> stringSplit(const std::string& s, const std::string& delim) {
    Vector<std::string> result;
    if (delim.empty()) { result.add(s); return result; }
    std::size_t start = 0, pos;
    while ((pos = s.find(delim, start)) != std::string::npos) {
        if (pos > start) result.add(s.substr(start, pos - start));
        start = pos + delim.size();
    }
    if (start < s.size()) result.add(s.substr(start));
    return result;
}

inline std::string integerToString(int n) { return std::to_string(n); }
inline std::string realToString(double d) {
    std::ostringstream oss;
    oss << d;
    return oss.str();
}

inline int stringToInteger(const std::string& s) {
    try {
        std::size_t idx;
        int value = std::stoi(trim(s), &idx);
        return value;
    } catch (...) {
        error("stringToInteger: \"" + s + "\" is not an integer");
    }
}

inline double stringToReal(const std::string& s) {
    try {
        return std::stod(trim(s));
    } catch (...) {
        error("stringToReal: \"" + s + "\" is not a real number");
    }
}

#endif // _stanford_strlib_h
