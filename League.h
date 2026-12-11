#ifndef LEAGUE_H
#define LEAGUE_H

#include <string>
#include <vector>
#include "Match.h"
#include "Team.h"

struct StandingsEntry {
    std::string teamName;
    int played;
    int wins;
    int draws;
    int losses;
    int goalsFor;
    int goalsAgainst;
    int goalDifference;
    int points;

    explicit StandingsEntry(std::string name);
    void updateFromMatch(const Match& match);
};

//  Responsinlie: Manages a collection of matches and team standings
// inlcuding sorting teams by points and goal difference.

class League{
    private:
        std::string name;
        std::vector<Match> matches;
        std::vector<Team> standings;

    public:
    //Constructor
    explicit League(std::string leagueName);

    //Getters
    std::string getName() const;
    const std::vector<Match>& getMatches() const;

    //Core operations
    void addMatch(const Match& m);
    std::vector<StandingsEntry> calculateStandings(const std::vector<Match>& matchList) const;
    void updateStandings();
    void sortStandingsByPoints();
    void displayMatches() const;
    void dsiplayStandings() const;

};
#endif // LEAGUE_H