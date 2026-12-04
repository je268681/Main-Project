#include "Match.h"
#include <iostream>

Match::Match(std::string home, std::string away, int hGoals, int aGoals,
            std::string stat, std::string league)
    : homeName(home), awayName(away), homeTeam(nullptr), awayTeam(nullptr),
      homeGoals(hGoals), awayGoals(aGoals), status(stat), leagueName(league) {}

std::string Match::getHomeName() const { return homeName; }
std::string Match::getAwayName() const { return awayName; }
Team* Match::getHomeTeam() const { return homeTeam; }
Team* Match::getAwayTeam() const { return awayTeam; }
int Match::getHomeGoals() const { return homeGoals; }
int Match::getAwayGoals() const { return awayGoals; }
std::string Match::getStatus() const { return status; }
std::string Match::getLeagueName() const { return leagueName; }
bool Match::isFinished() const { return status == "FT"; }

void Match::displayMatch() const {
    std::cout << homeName << " " << homeGoals << " - " << awayGoals
              << " " << awayName << " [" << status << "] (" << leagueName << ")\n";
}