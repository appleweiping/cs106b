/*
 * RosettaStone.cpp — Assignment 2, Part One: language identification
 * ------------------------------------------------------------------
 * Identifies the language a piece of text is written in by comparing its
 * character k-gram frequency profile against reference profiles built from
 * known-language corpora, using cosine similarity.
 *
 * Pipeline:
 *   kGramsIn(text, k)          -> Map<string,double> of raw k-gram counts
 *   normalize(profile)         -> unit-length profile (divide by its norm)
 *   topKGramsIn(profile, n)    -> keep only the n most frequent k-grams
 *                                 (selected with a PriorityQueue, per spec)
 *   cosineSimilarityOf(a, b)   -> dot product of two normalized profiles
 *   guessLanguageOf(text, ...) -> language of the best-matching corpus
 */
#include <cmath>
#include <string>
#include "map.h"
#include "priorityqueue.h"
#include "set.h"
#include "error.h"
#include "SimpleTest.h"
using namespace std;

/* A named reference corpus, already reduced to a normalized top-k profile. */
struct Corpus {
    string name;
    Map<string, double> profile;
};
/* Ordering so Corpus can live in a Set (keyed by name). */
static bool operator<(const Corpus& a, const Corpus& b) { return a.name < b.name; }

/*
 * Returns a map from each length-kGramLength substring of text to how many
 * times it appears. Returns an empty map if the text is shorter than one
 * k-gram; errors on a non-positive length.
 */
Map<string, double> kGramsIn(const string& text, int kGramLength) {
    if (kGramLength <= 0) error("kGramsIn: k-gram length must be positive");
    Map<string, double> counts;
    if ((int)text.length() < kGramLength) return counts;
    for (int i = 0; i + kGramLength <= (int)text.length(); i++) {
        counts[text.substr(i, kGramLength)] += 1;
    }
    return counts;
}

/*
 * Scales a profile to unit length: each value is divided by the square root
 * of the sum of the squares of all values. Errors if the profile has no
 * nonzero values (its norm would be zero).
 */
Map<string, double> normalize(const Map<string, double>& profile) {
    double sumSquares = 0;
    for (const string& key : profile) sumSquares += profile[key] * profile[key];
    if (sumSquares == 0) error("normalize: profile has no nonzero values");
    double norm = sqrt(sumSquares);
    Map<string, double> result;
    for (const string& key : profile) result[key] = profile[key] / norm;
    return result;
}

/*
 * Returns a profile containing only the numToKeep most frequent k-grams of
 * the input. Uses a PriorityQueue as a bounded min-heap: we keep the queue
 * at size numToKeep, evicting the current lowest-frequency entry whenever a
 * larger one arrives. (Ties are broken by the queue's FIFO order.)
 */
Map<string, double> topKGramsIn(const Map<string, double>& profile, int numToKeep) {
    if (numToKeep < 0) error("topKGramsIn: numToKeep cannot be negative");
    PriorityQueue<string> pq;   // priority == frequency; min at the front
    for (const string& key : profile) {
        pq.enqueue(key, profile[key]);
        if (pq.size() > numToKeep) pq.dequeue();   // drop the smallest
    }
    Map<string, double> result;
    while (!pq.isEmpty()) {
        string key = pq.dequeue();
        result[key] = profile[key];
    }
    return result;
}

/*
 * Cosine similarity of two normalized profiles: the sum over shared keys of
 * the product of the two values. (Because the inputs are unit vectors this
 * is exactly cos(angle); larger == more similar, max 1.0.)
 */
double cosineSimilarityOf(const Map<string, double>& lhs,
                          const Map<string, double>& rhs) {
    double total = 0;
    for (const string& key : lhs) {
        if (rhs.containsKey(key)) total += lhs[key] * rhs[key];
    }
    return total;
}

/*
 * Given the (already normalized, top-k) profile of some text and a set of
 * reference corpora, returns the name of the corpus most similar to the text.
 */
string guessLanguageOf(const Map<string, double>& textProfile,
                       const Set<Corpus>& corpora) {
    if (corpora.isEmpty()) error("guessLanguageOf: no corpora provided");
    string best;
    double bestScore = -1;
    for (const Corpus& c : corpora) {
        double score = cosineSimilarityOf(textProfile, c.profile);
        if (score > bestScore) {
            bestScore = score;
            best = c.name;
        }
    }
    return best;
}

/* Convenience: full pipeline from raw text to a comparable profile. */
static Map<string, double> profileFor(const string& text, int k, int topN) {
    return normalize(topKGramsIn(kGramsIn(text, k), topN));
}

/* ---- Provided tests ---- */

PROVIDED_TEST("kGramsIn counts substrings correctly") {
    Map<string, double> g = kGramsIn("aabaa", 2);
    EXPECT_EQUAL(g["aa"], 2);
    EXPECT_EQUAL(g["ab"], 1);
    EXPECT_EQUAL(g["ba"], 1);
    EXPECT_EQUAL(g.size(), 3);
}

PROVIDED_TEST("kGramsIn edge cases") {
    EXPECT_EQUAL(kGramsIn("hi", 5).size(), 0);   // text shorter than k
    EXPECT_ERROR(kGramsIn("hello", 0));
    EXPECT_ERROR(kGramsIn("hello", -2));
}

PROVIDED_TEST("normalize produces a unit vector") {
    Map<string, double> p; p["x"] = 3; p["y"] = 4;   // norm = 5
    Map<string, double> n = normalize(p);
    EXPECT_EQUAL(n["x"], 0.6);
    EXPECT_EQUAL(n["y"], 0.8);
    EXPECT_ERROR(normalize(Map<string, double>()));   // empty -> error
}

PROVIDED_TEST("topKGramsIn keeps only the most frequent entries") {
    Map<string, double> p;
    p["a"] = 10; p["b"] = 5; p["c"] = 1; p["d"] = 8;
    Map<string, double> top2 = topKGramsIn(p, 2);
    EXPECT_EQUAL(top2.size(), 2);
    EXPECT(top2.containsKey("a"));   // 10 and 8 are the two largest
    EXPECT(top2.containsKey("d"));
    EXPECT(!top2.containsKey("b"));
}

PROVIDED_TEST("cosineSimilarity of identical profiles is 1") {
    Map<string, double> p = profileFor("the quick brown fox", 3, 20);
    EXPECT_EQUAL(cosineSimilarityOf(p, p), 1);
}

PROVIDED_TEST("guessLanguageOf picks the closest corpus") {
    // Two toy corpora with very different letter statistics.
    Corpus english{"English", profileFor(
        "the theme of these theatres is the truth other than that", 3, 30)};
    Corpus xxxxx{"Xhosa-ish", profileFor(
        "xka xka nqa nqa xka nqa mba mba nqa xka mba xka", 3, 30)};
    Set<Corpus> corpora = {english, xxxxx};

    Map<string, double> englishText = profileFor(
        "the other theatre has the theme of truth", 3, 30);
    EXPECT_EQUAL(guessLanguageOf(englishText, corpora), "English");
}

/* ---- Student tests ---- */

STUDENT_TEST("topKGramsIn asking for more than exists returns everything") {
    Map<string, double> p; p["a"] = 1; p["b"] = 2;
    EXPECT_EQUAL(topKGramsIn(p, 10).size(), 2);
    EXPECT_EQUAL(topKGramsIn(p, 0).size(), 0);
}

STUDENT_TEST("cosine similarity of disjoint profiles is 0") {
    Map<string, double> a = normalize(kGramsIn("aaaa", 2));
    Map<string, double> b = normalize(kGramsIn("bbbb", 2));
    EXPECT_EQUAL(cosineSimilarityOf(a, b), 0);
}
