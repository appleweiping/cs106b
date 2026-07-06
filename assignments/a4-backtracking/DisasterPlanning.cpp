/*
 * DisasterPlanning.cpp — Assignment 4, Part Three: Disaster Planning
 * ------------------------------------------------------------------
 * A country is a graph of cities joined by roads. A city is "covered" if it
 * stockpiles emergency supplies OR at least one of its immediate neighbours
 * does. Question: can every city be covered using at most numCities supply
 * stockpiles?
 *
 * Naively trying all subsets of stockpile locations is exponential in a bad
 * way. The key insight (a dominating-set search): find any city that is not
 * yet covered, and recognise it MUST be covered by stockpiling either in
 * itself or in one of its neighbours. Branch on those few options only. This
 * prunes the search enormously versus enumerating all subsets.
 */
#include "DisasterPlanning.h"
using namespace std;

/* Returns the road network as a symmetric adjacency map (each city a key). */
static bool isCovered(const string& city, const Set<string>& supply,
                      const Map<string, Set<string>>& roads) {
    if (supply.contains(city)) return true;
    for (const string& neighbor : roads[city]) {
        if (supply.contains(neighbor)) return true;
    }
    return false;
}

/* Finds any city not yet covered, or "" if all are covered. */
static string firstUncovered(const Map<string, Set<string>>& roads,
                             const Set<string>& supply) {
    for (const string& city : roads) {
        if (!isCovered(city, supply, roads)) return city;
    }
    return "";
}

static bool canBeMadeReadyRec(const Map<string, Set<string>>& roads,
                              int numCities, Set<string>& supply) {
    string city = firstUncovered(roads, supply);
    if (city.empty()) return true;             // everything covered -> success
    if (numCities == 0) return false;          // out of stockpiles

    // `city` must be covered by stockpiling in itself or a neighbour.
    Set<string> candidates = roads[city] + city;
    for (const string& where : candidates) {
        supply.add(where);
        if (canBeMadeReadyRec(roads, numCities - 1, supply)) return true;
        supply.remove(where);                  // undo, try next candidate
    }
    return false;
}

bool canBeMadeDisasterReady(const Map<string, Set<string>>& roadNetwork,
                            int numCities, Set<string>& supplyLocations) {
    if (numCities < 0) error("canBeMadeDisasterReady: numCities cannot be negative");
    supplyLocations.clear();
    return canBeMadeReadyRec(roadNetwork, numCities, supplyLocations);
}
