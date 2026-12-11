#include "League.h"
#include <algorithm>
#include <map>

League::League(std::string leagueName) : name(leagueName) {}

std::string League::getName() const { return name; }
const std::vector<Match>& League::getMatches() const { return matches; }
void League::addMatch(const Match& m) { matches.push_back(m); }

StandingsEntry::StandingsEntry(std::string name)
    : teamName(name), played(0), wins(0), draws(0), losses(0),
      goalsFor(0), goalsAgainst(0), goalDifference(0), points(0) {}

void StandingsEntry::updateFromMatch(const Match& match) {
    if (!match.isFinished()) return;

    int scored;
    int conceded;
    if (teamName == match.getHomeName()) {
        scored = match.getHomeGoals();
        conceded = match.getAwayGoals();
    } else if (teamName == match.getAwayName()) {
        scored = match.getAwayGoals();
        conceded = match.getHomeGoals();
    } else {
        return;
    }

    ++played;
    goalsFor += scored;
    goalsAgainst += conceded;
    if (scored > conceded) {
        ++wins;
        points += 3;
    } else if (scored == conceded) {
        ++draws;
        ++points;
    } else {
        ++losses;
    }
    goalDifference = goalsFor - goalsAgainst;
}

std::vector<StandingsEntry> League::calculateStandings(const std::vector<Match>& matchList) const {
    std::map<std::string, StandingsEntry> entries;
    for (const Match& match : matchList) {
        if (!match.isFinished()) continue;

        const std::string homeName = match.getHomeName();
        const std::string awayName = match.getAwayName();
        if (entries.find(homeName) == entries.end()) {
            entries.emplace(homeName, StandingsEntry(homeName));
        }
        if (entries.find(awayName) == entries.end()) {
            entries.emplace(awayName, StandingsEntry(awayName));
        }
        entries.at(homeName).updateFromMatch(match);
        entries.at(awayName).updateFromMatch(match);
    }

    std::vector<StandingsEntry> standings;
    standings.reserve(entries.size());
    for (const auto& entry : entries) {
        standings.push_back(entry.second);
    }
    std::sort(standings.begin(), standings.end(),
        [](const StandingsEntry& left, const StandingsEntry& right) {
            if (left.points != right.points) return left.points > right.points;
            if (left.goalDifference != right.goalDifference) {
                return left.goalDifference > right.goalDifference;
            }
            if (left.goalsFor != right.goalsFor) return left.goalsFor > right.goalsFor;
            return left.teamName < right.teamName;
        });
    return standings;
}

void League::updateStandings() {}
void League::sortStandingsByPoints() {}
void League::displayMatches() const {}
void League::dsiplayStandings() const {}