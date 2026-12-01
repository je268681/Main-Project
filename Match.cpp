#include "Match.h"

Match::Match(std::string, std::string, int hGoals, int aGoals, 
            std::string stat, std::string league)
    : homeTeam(nullptr), awayTeam(nullptr), homeGoals(hGoals), awayGoals(aGoals), 
      status(stat), leagueName(league) {}
      
Team* Match::getHomeTeam() const { return homeTeam; }
Team* Match::getAwayTeam() const { return awayTeam; }
int Match::getHomeGoals() const { return homeGoals; }
int Match::getAwayGoals() const { return awayGoals; }
std::string Match::getStatus() const { return status; }
std::string Match::getLeagueName() const {return leagueName; }
bool Match::isFinished() const { return status == "FT"; }
void Match::displayMatch() const {}
