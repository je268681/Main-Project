#include "DataManager.h"
#include <fstream>
#include <sstream>
#include <iostream>

DataManager::DataManager(std::string filePath) : csvFilePath(filePath) {}

std::vector<Match> DataManager::loadMatchesFromCsv(const std::string& filePath, std::vector<Match>& teams) {
    std::vector<Match> matches;
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cout << "Could not open file: " << filePath << "\n";
        return matches;
    }

    std::string line, home, away, status, league;
    int hGoals = 0, aGoals = 0;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::getline(ss, home, ',');
        std::getline(ss, away, ',');
        ss >> hGoals;
        ss.ignore();
        ss >> aGoals;
        ss.ignore();
        std::getline(ss, status, ',');
        std::getline(ss, league);

        matches.push_back(Match(home, away, hGoals, aGoals, status, league));
    }

    return matches;
}