#include "Dashboard.h"
#include <iomanip>
#include <iostream>
#include <limits>

Dashboard::Dashboard(League* targetLeague, UserFavorites* userFavs, std::vector<Match>* matchList)
    : league(targetLeague), favorites(userFavs), matches(matchList) {}
void Dashboard::showMenu() {
    int choice = -1;
    while (choice !=0) {
        std::cout << "\n1. Show Favorite Teams\n2. Show League Standings\n"
                     "3. Add Match Result\n0. Exit\nChoice: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (choice == 1){
            showFavoritesMatches();
        } else if (choice == 2) {
            showStandings();
        } else if (choice == 3) {
            addMatchResult();
        }
    }
}
void Dashboard::showOverview() const {}

void Dashboard::addMatchResult() {
    if (!matches) {
        std::cout << "Match results are unavailable.\n";
        return;
    }

    std::string homeName;
    std::string awayName;
    std::string status;
    std::string leagueName;
    int homeGoals;
    int awayGoals;

    std::cout << "Home team: ";
    if (!std::getline(std::cin, homeName)) return;
    std::cout << "Away team: ";
    if (!std::getline(std::cin, awayName)) return;
    std::cout << "Home goals: ";
    if (!(std::cin >> homeGoals)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid goal count. Match was not added.\n";
        return;
    }
    std::cout << "Away goals: ";
    if (!(std::cin >> awayGoals)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid goal count. Match was not added.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Match status: ";
    if (!std::getline(std::cin, status)) return;
    std::cout << "League name: ";
    if (!std::getline(std::cin, leagueName)) return;

    matches->emplace_back(homeName, awayName, homeGoals, awayGoals, status, leagueName);
}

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