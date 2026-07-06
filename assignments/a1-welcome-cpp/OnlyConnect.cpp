/*
 * OnlyConnect.cpp — Assignment 1, Part Two: "Only Connect"
 * --------------------------------------------------------
 * onlyConnectize(phrase) removes every character that is not a consonant,
 * upper-cases the survivors, and returns the result. Vowels (a, e, i, o, u)
 * are dropped; the letter Y is KEPT (treated as a consonant); digits,
 * spaces and punctuation are dropped. Implemented recursively, per spec —
 * no loops.
 *
 *   onlyConnectize("Elena Kagan")  == "LNKGN"
 *   onlyConnectize("and")          == "ND"
 */
#include <cctype>
#include <string>
#include "SimpleTest.h"
using namespace std;

/* True for an alphabetic character that is not one of AEIOU (case-insensitive). */
static bool isConsonant(char ch) {
    if (!isalpha(static_cast<unsigned char>(ch))) return false;
    char lower = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return lower != 'a' && lower != 'e' && lower != 'i' &&
           lower != 'o' && lower != 'u';
}

string onlyConnectize(const string& phrase) {
    if (phrase.empty()) return "";                 // base case
    char first = phrase[0];
    string rest = onlyConnectize(phrase.substr(1));
    if (isConsonant(first)) {
        return static_cast<char>(toupper(static_cast<unsigned char>(first))) + rest;
    }
    return rest;                                    // drop non-consonants
}

/* ---- Provided tests ---- */

PROVIDED_TEST("Only removes vowels/spaces, keeps consonants incl. Y") {
    EXPECT_EQUAL(onlyConnectize("Elena Kagan"), "LNKGN");
    EXPECT_EQUAL(onlyConnectize("and"), "ND");
    EXPECT_EQUAL(onlyConnectize("Amy Yang"), "MYYNG");
}

PROVIDED_TEST("Handles empty and all-vowel strings") {
    EXPECT_EQUAL(onlyConnectize(""), "");
    EXPECT_EQUAL(onlyConnectize("aeiou AEIOU"), "");
}

PROVIDED_TEST("Strips digits and punctuation") {
    EXPECT_EQUAL(onlyConnectize("Hello, World! 123"), "HLLWRLD");
}

/* ---- Student tests ---- */

STUDENT_TEST("Y is a consonant in every position") {
    EXPECT_EQUAL(onlyConnectize("yummy"), "YMMY");
    EXPECT_EQUAL(onlyConnectize("SKY"), "SKY");
}

STUDENT_TEST("Whitespace-only input yields empty string") {
    EXPECT_EQUAL(onlyConnectize("   \t\n"), "");
}
