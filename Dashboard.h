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
    
    public:
        Dashboard(League* targetLeague, UserFavorites* userFavs);

        void showMenu() const;
        void showOverview() const;
        void showStandings() const;
        void showFavoritesMatches() const;

};

#endif // DASHBOARD_H