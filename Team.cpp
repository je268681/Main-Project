#include "Team.h"
#include "iostream"

Team:: Team(std::string teamName)
    : name(teamName), matchesPlayed(0), wins(0), draws(0), losses(0), goalsFor(0), goalsAgainst(0) {}

std::string Team::getName() const {return name; }
int Team::getPoints() const {
    return (wins * 3) + draws; 
}
int Team::getGoalsDIfference() const {return goalsFor - goalsAgainst; }
int Team::getMatchesPlayed() const {return matchesPlayed; }
void Team::recordMatchResult(int, int) {}
void Team::displayStats() const {}