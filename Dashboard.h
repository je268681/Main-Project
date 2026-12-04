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
        const std::vector<Match>* matches;
    public:
        Dashboard(League* targetLeague, UserFavorites* userFavs, const std::vector<Match>* matchList);

        void showMenu() const;
        void showOverview() const;
        void showStandings() const;
        void showFavoritesMatches() const;

};

#endif // DASHBOARD_H