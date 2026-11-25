#ifndef USERFAVORITES_H
#define USERFAVORITES_H

#include <string>
#include <vector>
#include "Match.h"
#include "Team.h"

//Responsible: Manages user pinned favorite teams and provides filtering 
//to highlight or extract favorite matches from a full fixture list

class UserFavorites {
    private:
        std::vector<Team*> favoriteTeams;
        Team* primaryFavorite;

    public:
        UserFavorites();

        //Favorite Management
        void addFavorite(Team* team);
        void removeFavorite(Team* team);
        void setPrimaryFavorite(Team* team);
        bool isFavorite(const Team* team) const;
        Team* getPrimaryFavorite() const;

        // Filtering
        std::vector<Match> filterFavoriteMatches(const std::vector<Match>& allMatches) const;

};
#endif // USERFAVORITES_H