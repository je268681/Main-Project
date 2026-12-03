#include "League.h"

League::League(std::string leagueName) : name(leagueName) {}

std::string League::getName() const { return name; }
const std::vector<Match>& League::getMatches() const { return matches; }
void League::addMatch(const Match& m) { matches.push_back(m); }
void League::updateStandings() {}
void League::sortStandingsByPoints() {}
void League::displayMatches() const {}
void League::dsiplayStandings() const {}