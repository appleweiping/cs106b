/*
 * Matchmaker.cpp — Assignment 4, Part Two: Matchmaker
 * ---------------------------------------------------
 * Two graph-matching problems solved by recursive backtracking.
 *
 * Milestone 1 — hasPerfectMatching:
 *   Given an undirected "who is willing to pair with whom" graph, decide
 *   whether everyone can be paired off simultaneously (a perfect matching).
 *   Strategy: take any still-unmatched person, try pairing them with each of
 *   their willing, still-unmatched partners, and recurse. If every neighbour
 *   fails, no perfect matching exists through this branch.
 *
 * Milestone 2 — maximumWeightMatching:
 *   Now each willing pairing carries an integer weight (quality). Find the
 *   matching (not necessarily perfect — people may stay unmatched) whose
 *   total weight is greatest. Strategy: pick any unmatched person; branch on
 *   leaving them unmatched vs. pairing them with each willing partner, and
 *   keep the best-scoring result.
 */
#include "Matchmaker.h"
#include "vector.h"
using namespace std;

/* --- Milestone 1: perfect matching --- */

/* Recursively matches the people in `remaining` (a set of names). */
static bool hasPerfectMatchingRec(const Map<string, Set<string>>& links,
                                  Set<string>& remaining, Set<Pair>& matching) {
    if (remaining.isEmpty()) return true;        // everyone paired -> success

    string person = remaining.first();
    // Try each willing partner who is still available.
    for (const string& partner : links[person]) {
        if (remaining.contains(partner) && partner != person) {
            Set<string> next = remaining - person - partner;
            matching.add(Pair(person, partner));
            if (hasPerfectMatchingRec(links, next, matching)) return true;
            matching.remove(Pair(person, partner));   // undo, keep searching
        }
    }
    return false;   // no partner worked for `person`
}

bool hasPerfectMatching(const Map<string, Set<string>>& possibleLinks,
                        Set<Pair>& matching) {
    matching.clear();
    Set<string> everyone;
    for (const string& person : possibleLinks) everyone.add(person);
    if (everyone.size() % 2 != 0) return false;   // odd count can't be perfect
    return hasPerfectMatchingRec(possibleLinks, everyone, matching);
}

/* --- Milestone 2: maximum-weight matching --- */

static int weightBetween(const Map<string, Map<string, int>>& links,
                         const string& p, const string& q) {
    return links[p][q];
}

/* Returns the highest-weight matching over the still-available `remaining`. */
static Set<Pair> maxWeightRec(const Map<string, Map<string, int>>& links,
                              Set<string> remaining, int& bestWeight) {
    if (remaining.isEmpty()) { bestWeight = 0; return {}; }

    string person = remaining.first();

    // Option A: leave `person` unmatched.
    int weightA;
    Set<Pair> bestSoFar = maxWeightRec(links, remaining - person, weightA);
    int bestValue = weightA;

    // Option B: pair `person` with each willing, available partner.
    const Map<string, int>& partners = links[person];
    for (const string& partner : partners) {
        if (remaining.contains(partner) && partner != person) {
            int subWeight;
            Set<Pair> sub =
                maxWeightRec(links, remaining - person - partner, subWeight);
            int total = subWeight + weightBetween(links, person, partner);
            if (total > bestValue) {
                bestValue = total;
                bestSoFar = sub + Pair(person, partner);
            }
        }
    }
    bestWeight = bestValue;
    return bestSoFar;
}

Set<Pair> maximumWeightMatching(
    const Map<string, Map<string, int>>& possibleLinks) {
    Set<string> everyone;
    for (const string& person : possibleLinks) everyone.add(person);
    int weight;
    return maxWeightRec(possibleLinks, everyone, weight);
}
