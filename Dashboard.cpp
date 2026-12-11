#include "Dashboard.h"
#include <iomanip>
#include <iostream>

Dashboard::Dashboard(League* targetLeague, UserFavorites* userFavs, const std::vector<Match>* matchList)
    : league(targetLeague), favorites(userFavs), matches(matchList) {}
void Dashboard::showMenu() const {
    int choice = -1;
    while (choice !=0) {
        std::cout << "\n1. Show Favorite Teams\n2. Show League Standings\n0. Exit\nChoice: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore(10000, '\n');
        if (choice == 1){
            showFavoritesMatches();
        } else if (choice == 2) {
            showStandings();
        }
    }
}
void Dashboard::showOverview() const {}
void Dashboard::showStandings() const {
    if (!league || !matches) {
        std::cout << "Standings are unavailable.\n";
        return;
    }

    const std::vector<StandingsEntry> standings = league->calculateStandings(*matches);
    std::cout << "\n" << league->getName() << " Standings\n";
    std::cout << std::left << std::setw(5) << "Pos"
              << std::setw(22) << "Team"
              << std::right << std::setw(4) << "P"
              << std::setw(4) << "W"
              << std::setw(4) << "D"
              << std::setw(4) << "L"
              << std::setw(5) << "GF"
              << std::setw(5) << "GA"
              << std::setw(5) << "GD"
              << std::setw(6) << "Pts" << "\n";

    if (standings.empty()) {
        std::cout << "No finished matches available.\n";
        return;
    }

    for (std::size_t i = 0; i < standings.size(); ++i) {
        const StandingsEntry& entry = standings[i];
        std::cout << std::left << std::setw(5) << i + 1
                  << std::setw(22) << entry.teamName
                  << std::right << std::setw(4) << entry.played
                  << std::setw(4) << entry.wins
                  << std::setw(4) << entry.draws
                  << std::setw(4) << entry.losses
                  << std::setw(5) << entry.goalsFor
                  << std::setw(5) << entry.goalsAgainst
                  << std::setw(5) << entry.goalDifference
                  << std::setw(6) << entry.points << "\n";
    }
}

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