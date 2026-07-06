/*
 * DisasterPlanning.h — declaration for Assignment 4 Part Three.
 */
#ifndef _disaster_planning_h
#define _disaster_planning_h

#include <string>
#include "map.h"
#include "set.h"
#include "error.h"

/*
 * Returns true iff every city in roadNetwork can be covered (holds supplies
 * or borders a city that does) using at most numCities stockpile locations.
 * On success, supplyLocations is filled with a valid set of stockpile cities.
 * roadNetwork must be symmetric (if A lists B, B lists A) and every city must
 * appear as a key.
 */
bool canBeMadeDisasterReady(const Map<std::string, Set<std::string>>& roadNetwork,
                            int numCities, Set<std::string>& supplyLocations);

#endif // _disaster_planning_h
