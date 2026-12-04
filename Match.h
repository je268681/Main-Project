#ifndef MATCH_H
#define MATCH_H

#include <string>
#include "Team.h"
 // Responsible: Represents an indvidual soccer match, storing scores,
 // team names, current status (FT, HT, Live), and league association 
 class Match {
    private: 
        Team* homeTeam;
        Team* awayTeam;
        int homeGoals;
        int awayGoals;
        std::string homeName;
        std::string awayName;
        std::string status; // (FT, HT, NS[not started])
        std::string leagueName; //" like Premire league"
 
    public:
    //Constructor
    Match(std::string home, std::string away, int hGoals, int aGoals, std::string stat, std::string league);

    //Getters
    Team* getHomeTeam() const;
    Team* getAwayTeam() const;
    int getHomeGoals() const;
    int getAwayGoals() const;
    std::string getHomeName() const;
    std::string getAwayName() const;
    std::string getStatus() const;
    std::string getLeagueName() const;

    //Helper opertaions
    bool isFinished() const;
    void displayMatch() const;
};

#endif// MATCH_H