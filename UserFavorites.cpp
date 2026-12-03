#include "UserFavorites.h"
#include <algorithm>

UserFavorites::UserFavorites() : primaryFavorite(nullptr) {}

void UserFavorites::addFavorite(Team* team) {
    if (team && !isFavorite(team)) {
        favoriteTeams.push_back(team);
        if (!primaryFavorite) primaryFavorite = team;
    }
}

void UserFavorites::removeFavorite(Team* team) {
    favoriteTeams.erase(
        std::remove(favoriteTeams.begin(), favoriteTeams.end(), team),
        favoriteTeams.end()
    );
    if (primaryFavorite == team) {
        primaryFavorite = favoriteTeams.empty() ? nullptr : favoriteTeams.front();
    }
}

void UserFavorites::setPrimaryFavorite(Team* team) {
    if (!team) return;
    addFavorite(team);
    primaryFavorite = team;
}

bool UserFavorites::isFavorite(const Team* team) const {
    return team && std::find(favoriteTeams.begin(), favoriteTeams.end(), team) != favoriteTeams.end();
}

Team* UserFavorites::getPrimaryFavorite() const { return primaryFavorite; }

std::vector<Match> UserFavorites::filterFavoriteMatches(const std::vector<Match>&) const {
    return {};
}