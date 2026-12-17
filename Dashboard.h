#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "League.h"
#include "UserFavorites.h"

//Handles menunavigation and displaying live scores,
// League standings, and favorites team matches.
class Dashboard {
    private:
        League* league;
        UserFavorites* favorites;
        std::vector<Match>* matches;
    public:
        Dashboard(League* targetLeague, UserFavorites* userFavs, std::vector<Match>* matchList);

        void showMenu();
        void showOverview() const;
        void showStandings() const;
        void showFavoritesMatches() const;
        void addMatchResult();

};

#endif // DASHBOARD_H