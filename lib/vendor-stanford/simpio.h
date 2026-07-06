/*
 * simpio.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * ----------------------------------------------------------------------
 * Minimal console input helpers. Only the functions CS106B assignment code
 * actually references are provided. Clean-room re-implementation.
 */
#ifndef _stanford_simpio_h
#define _stanford_simpio_h

#include <iostream>
#include <string>
#include "strlib.h"

inline std::string getLine(const std::string& prompt = "") {
    if (!prompt.empty()) std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

inline int getInteger(const std::string& prompt = "") {
    return stringToInteger(getLine(prompt));
}

inline double getReal(const std::string& prompt = "") {
    return stringToReal(getLine(prompt));
}

inline bool getYesOrNo(const std::string& prompt = "") {
    std::string line = toLowerCase(trim(getLine(prompt)));
    return line == "y" || line == "yes";
}

#endif // _stanford_simpio_h
