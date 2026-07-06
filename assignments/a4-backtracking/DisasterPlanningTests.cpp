/*
 * DisasterPlanningTests.cpp — tests for Assignment 4 Part Three.
 */
#include "DisasterPlanning.h"
#include "vector.h"
#include "SimpleTest.h"
using namespace std;

/* Builds a symmetric road network from an edge list. */
static Map<string, Set<string>> makeNetwork(
        const Vector<pair<string, string>>& edges,
        const Vector<string>& isolated = {}) {
    Map<string, Set<string>> net;
    for (const string& c : isolated) net[c] = {};
    for (const auto& e : edges) {
        net[e.first].add(e.second);
        net[e.second].add(e.first);
    }
    return net;
}

/* Confirms a supply set actually covers every city, within the budget. */
static bool coversEverything(const Map<string, Set<string>>& net,
                             const Set<string>& supply, int budget) {
    if (supply.size() > budget) return false;
    for (const string& city : net) {
        bool ok = supply.contains(city);
        for (const string& n : net[city]) if (supply.contains(n)) ok = true;
        if (!ok) return false;
    }
    return true;
}

PROVIDED_TEST("Empty country is trivially ready with zero stockpiles") {
    Set<string> supply;
    EXPECT(canBeMadeDisasterReady({}, 0, supply));
    EXPECT_EQUAL(supply.size(), 0);
}

PROVIDED_TEST("A single isolated city needs its own stockpile") {
    auto net = makeNetwork({}, {"A"});
    Set<string> supply;
    EXPECT(!canBeMadeDisasterReady(net, 0, supply));   // 0 budget fails
    EXPECT(canBeMadeDisasterReady(net, 1, supply));    // 1 covers it
    EXPECT(coversEverything(net, supply, 1));
}

PROVIDED_TEST("A star can be covered by stockpiling the center only") {
    // Center C with four leaves; one stockpile at C covers everyone.
    auto net = makeNetwork({{"C","A"},{"C","B"},{"C","D"},{"C","E"}});
    Set<string> supply;
    EXPECT(canBeMadeDisasterReady(net, 1, supply));
    EXPECT(supply.contains("C"));
    EXPECT(coversEverything(net, supply, 1));
}

PROVIDED_TEST("A path of five needs two stockpiles, not one") {
    auto net = makeNetwork({{"A","B"},{"B","C"},{"C","D"},{"D","E"}});
    Set<string> supply;
    EXPECT(!canBeMadeDisasterReady(net, 1, supply));
    EXPECT(canBeMadeDisasterReady(net, 2, supply));
    EXPECT(coversEverything(net, supply, 2));
}

PROVIDED_TEST("Two disconnected components each need coverage") {
    // Two separate edges: A-B and C-D. Each needs one stockpile -> 2 total.
    auto net = makeNetwork({{"A","B"},{"C","D"}});
    Set<string> supply;
    EXPECT(!canBeMadeDisasterReady(net, 1, supply));
    EXPECT(canBeMadeDisasterReady(net, 2, supply));
    EXPECT(coversEverything(net, supply, 2));
}

PROVIDED_TEST("Negative budget reports an error") {
    Set<string> supply;
    EXPECT_ERROR(canBeMadeDisasterReady({}, -1, supply));
}

/* ---- Student tests ---- */

STUDENT_TEST("A ring of six can be covered with two well-placed stockpiles") {
    // Hexagon A-B-C-D-E-F-A. Stockpiling two opposite cities covers all six.
    auto net = makeNetwork({{"A","B"},{"B","C"},{"C","D"},
                            {"D","E"},{"E","F"},{"F","A"}});
    Set<string> supply;
    EXPECT(canBeMadeDisasterReady(net, 2, supply));
    EXPECT(coversEverything(net, supply, 2));
    EXPECT(!canBeMadeDisasterReady(net, 1, supply));
}
