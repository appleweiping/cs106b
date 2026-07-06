/*
 * MatchmakerTests.cpp — tests for Assignment 4 Part Two (Matchmaker).
 */
#include "Matchmaker.h"
#include "SimpleTest.h"
using namespace std;

/* Helper to build a symmetric "willing to pair" graph from a list of edges. */
static Map<string, Set<string>> makeLinks(
        const Vector<pair<string, string>>& edges) {
    Map<string, Set<string>> links;
    for (const auto& e : edges) {
        links[e.first].add(e.second);
        links[e.second].add(e.first);
        // Make sure isolated-listed people still appear as keys.
        if (!links.containsKey(e.first)) links[e.first] = {};
        if (!links.containsKey(e.second)) links[e.second] = {};
    }
    return links;
}

/* Verifies a matching is internally consistent for the given link graph. */
static bool isValidMatching(const Map<string, Set<string>>& links,
                            const Set<Pair>& matching) {
    Set<string> used;
    for (const Pair& p : matching) {
        if (!links[p.first()].contains(p.second())) return false;  // not willing
        if (used.contains(p.first()) || used.contains(p.second())) return false;
        used.add(p.first());
        used.add(p.second());
    }
    return true;
}

/* ---- Perfect matching ---- */

PROVIDED_TEST("Empty graph has a (trivial) perfect matching") {
    Set<Pair> m;
    EXPECT(hasPerfectMatching({}, m));
    EXPECT_EQUAL(m.size(), 0);
}

PROVIDED_TEST("Odd number of people cannot be perfectly matched") {
    auto links = makeLinks({{"A", "B"}, {"B", "C"}, {"A", "C"}});
    Set<Pair> m;
    EXPECT(!hasPerfectMatching(links, m));
}

PROVIDED_TEST("Simple two-person mutual pairing matches") {
    auto links = makeLinks({{"A", "B"}});
    Set<Pair> m;
    EXPECT(hasPerfectMatching(links, m));
    EXPECT_EQUAL(m.size(), 1);
    EXPECT(m.contains(Pair("A", "B")));
}

PROVIDED_TEST("A path of four can be perfectly matched") {
    auto links = makeLinks({{"A", "B"}, {"B", "C"}, {"C", "D"}});
    Set<Pair> m;
    EXPECT(hasPerfectMatching(links, m));
    EXPECT(isValidMatching(links, m));
    EXPECT_EQUAL(m.size(), 2);   // A-B and C-D
}

PROVIDED_TEST("A star graph of four cannot be perfectly matched") {
    // Center C connected to three leaves; only one leaf can pair with C.
    auto links = makeLinks({{"C", "A"}, {"C", "B"}, {"C", "D"}});
    Set<Pair> m;
    EXPECT(!hasPerfectMatching(links, m));
}

/* ---- Maximum-weight matching ---- */

PROVIDED_TEST("Max-weight matching of an empty graph is empty") {
    EXPECT_EQUAL(maximumWeightMatching({}).size(), 0);
}

PROVIDED_TEST("Max-weight picks the heavier of two competing edges") {
    Map<string, Map<string, int>> links;
    links["A"]["B"] = 5;  links["B"]["A"] = 5;
    links["A"]["C"] = 8;  links["C"]["A"] = 8;
    // A can pair with B (5) or C (8) but not both; pick C.
    Set<Pair> best = maximumWeightMatching(links);
    EXPECT_EQUAL(best.size(), 1);
    EXPECT(best.contains(Pair("A", "C")));
}

PROVIDED_TEST("Max-weight may leave someone unmatched to gain total weight") {
    // Triangle: A-B=1, B-C=1, A-C=100. Best is just A-C for 100.
    Map<string, Map<string, int>> links;
    links["A"]["B"] = 1;   links["B"]["A"] = 1;
    links["B"]["C"] = 1;   links["C"]["B"] = 1;
    links["A"]["C"] = 100; links["C"]["A"] = 100;
    Set<Pair> best = maximumWeightMatching(links);
    EXPECT_EQUAL(best.size(), 1);
    EXPECT(best.contains(Pair("A", "C")));
}

PROVIDED_TEST("Max-weight combines disjoint heavy edges") {
    // Two independent heavy edges should both be taken.
    Map<string, Map<string, int>> links;
    links["A"]["B"] = 10; links["B"]["A"] = 10;
    links["C"]["D"] = 20; links["D"]["C"] = 20;
    Set<Pair> best = maximumWeightMatching(links);
    EXPECT_EQUAL(best.size(), 2);
    EXPECT(best.contains(Pair("A", "B")));
    EXPECT(best.contains(Pair("C", "D")));
}

/* ---- Student tests ---- */

STUDENT_TEST("A five-cycle has no perfect matching but a four-cycle does") {
    auto c5 = makeLinks({{"A","B"},{"B","C"},{"C","D"},{"D","E"},{"E","A"}});
    Set<Pair> m;
    EXPECT(!hasPerfectMatching(c5, m));

    auto c4 = makeLinks({{"A","B"},{"B","C"},{"C","D"},{"D","A"}});
    EXPECT(hasPerfectMatching(c4, m));
    EXPECT(isValidMatching(c4, m));
}
