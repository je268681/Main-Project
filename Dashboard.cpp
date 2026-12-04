#include "Dashboard.h"
#include <iostream>

Dashboard::Dashboard(League* targetLeague, UserFavorites* userFavs, const std::vector<Match>* matchList)
    : league(targetLeague), favorites(userFavs), matches(matchList) {}
void Dashboard::showMenu() const {
    int choice = -1;
    while (choice !=0) {
        std::cout << "\n1. Show Favorite Teams\n0. Exit\nChoice: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore(10000, '\n');
        if (choice == 1){
            showFavoritesMatches();
        }
    }
}
void Dashboard::showOverview() const {}
void Dashboard::showStandings() const {}

void Dashboard::showFavoritesMatches() const {
    if (!favorites) return;
    Team* primary = favorites->getPrimaryFavorite();
    if (!primary || !favorites->isFavorite(primary)) {
        std::cout << "No favorite teams set.\n";
        return;
    }
    std::cout << "Primary Favorite Team: " << primary->getName() << "\n";
    if (!matches) return;

    std::string favName = primary->getName();
    for (size_t i = 0; i < matches->size(); i++) {
        if ((*matches)[i].getHomeName() == favName || (*matches)[i].getAwayName() == favName) {
            (*matches)[i].displayMatch();
        }
    }
}