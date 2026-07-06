/*
 * WhatAreYouDoing.cpp — Assignment 3, Part Three: "What Are YOU Doing?"
 * ---------------------------------------------------------------------
 * Given a sentence, returns the set of ALL ways to emphasise it, where an
 * "emphasis" chooses, independently for each word, whether that word is in
 * all-lowercase or ALL-UPPERCASE. Non-word tokens (spaces, punctuation) are
 * left untouched and do not multiply the count. For a sentence of w words
 * there are exactly 2^w emphases.
 *
 * The sentence is first split into tokens (runs of letters vs. runs of
 * non-letters). The recursion then walks the tokens: at each word token it
 * branches into the lowercase and uppercase choice; non-word tokens are
 * copied through unchanged.
 */
#include <cctype>
#include <string>
#include "set.h"
#include "strlib.h"
#include "vector.h"
#include "SimpleTest.h"
using namespace std;

/* Splits text into maximal runs of letters and maximal runs of non-letters. */
static Vector<string> tokenize(const string& text) {
    Vector<string> tokens;
    string current;
    bool currentIsAlpha = false;
    for (char ch : text) {
        bool isAlpha = isalpha(static_cast<unsigned char>(ch));
        if (!current.empty() && isAlpha != currentIsAlpha) {
            tokens.add(current);
            current.clear();
        }
        current += ch;
        currentIsAlpha = isAlpha;
    }
    if (!current.empty()) tokens.add(current);
    return tokens;
}

static bool isWord(const string& token) {
    return !token.empty() && isalpha(static_cast<unsigned char>(token[0]));
}

/* Recursively builds every emphasis by appending choices for tokens[index..]. */
static void allEmphasesRec(const Vector<string>& tokens, int index,
                           const string& soFar, Set<string>& results) {
    if (index == tokens.size()) {
        results.add(soFar);
        return;
    }
    const string& tok = tokens[index];
    if (isWord(tok)) {
        allEmphasesRec(tokens, index + 1, soFar + toLowerCase(tok), results);
        allEmphasesRec(tokens, index + 1, soFar + toUpperCase(tok), results);
    } else {
        allEmphasesRec(tokens, index + 1, soFar + tok, results);
    }
}

Set<string> allEmphasesOf(const string& sentence) {
    Set<string> results;
    allEmphasesRec(tokenize(sentence), 0, "", results);
    return results;
}

/* ---- Provided tests ---- */

PROVIDED_TEST("A single word has two emphases") {
    Set<string> e = allEmphasesOf("Hello");
    EXPECT_EQUAL(e.size(), 2);
    EXPECT(e.contains("hello"));
    EXPECT(e.contains("HELLO"));
}

PROVIDED_TEST("Punctuation and spacing are preserved, not multiplied") {
    Set<string> e = allEmphasesOf("Hi, world!");
    EXPECT_EQUAL(e.size(), 4);   // two words -> 2^2
    EXPECT(e.contains("hi, world!"));
    EXPECT(e.contains("HI, world!"));
    EXPECT(e.contains("hi, WORLD!"));
    EXPECT(e.contains("HI, WORLD!"));
}

PROVIDED_TEST("Four-word sentence yields sixteen emphases") {
    EXPECT_EQUAL(allEmphasesOf("What are you doing").size(), 16);
}

PROVIDED_TEST("A sentence with no words has one (unchanged) emphasis") {
    Set<string> e = allEmphasesOf("!!! ...");
    EXPECT_EQUAL(e.size(), 1);
    EXPECT(e.contains("!!! ..."));
}

PROVIDED_TEST("Empty string yields one empty emphasis") {
    Set<string> e = allEmphasesOf("");
    EXPECT_EQUAL(e.size(), 1);
    EXPECT(e.contains(""));
}

/* ---- Student tests ---- */

STUDENT_TEST("Repeated word collapses via the Set (case makes them distinct)") {
    // "go go" -> {go go, GO go, go GO, GO GO} = 4 distinct.
    EXPECT_EQUAL(allEmphasesOf("go go").size(), 4);
}
