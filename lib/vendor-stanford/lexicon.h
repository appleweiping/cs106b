/*
 * lexicon.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * -----------------------------------------------------------------------
 * A Lexicon: a set of lowercase words supporting whole-word lookup and
 * prefix lookup, which is what CS106B recursion/backtracking word problems
 * use. Implemented as an ordered set with a binary-search prefix probe
 * (functionally identical to Stanford's trie/DAWG for these queries).
 * Clean-room re-implementation.
 */
#ifndef _stanford_lexicon_h
#define _stanford_lexicon_h

#include <fstream>
#include <set>
#include <string>
#include "error.h"
#include "strlib.h"

class Lexicon {
public:
    Lexicon() = default;

    /* Loads one lowercase word per line from the given file. */
    explicit Lexicon(const std::string& filename) { addWordsFromFile(filename); }

    void add(const std::string& word) { _words.insert(toLowerCase(trim(word))); }

    void addWordsFromFile(const std::string& filename) {
        std::ifstream in(filename);
        if (!in) error("Lexicon: cannot open file " + filename);
        std::string line;
        while (std::getline(in, line)) {
            std::string w = trim(line);
            if (!w.empty()) _words.insert(toLowerCase(w));
        }
    }

    bool contains(const std::string& word) const {
        return _words.find(toLowerCase(word)) != _words.end();
    }

    /* True if any contained word starts with prefix. */
    bool containsPrefix(const std::string& prefix) const {
        std::string p = toLowerCase(prefix);
        auto it = _words.lower_bound(p);
        if (it == _words.end()) return false;
        return it->compare(0, p.size(), p) == 0;
    }

    bool isEmpty() const { return _words.empty(); }
    int size() const { return static_cast<int>(_words.size()); }

    using const_iterator = std::set<std::string>::const_iterator;
    const_iterator begin() const { return _words.begin(); }
    const_iterator end() const { return _words.end(); }

private:
    std::set<std::string> _words;
};

#endif // _stanford_lexicon_h
