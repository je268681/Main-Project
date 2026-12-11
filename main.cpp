#include <vector>
#include "UserFavorites.h"
#include "Team.h"
#include "Match.h"
#include "DataManager.h"
#include "Dashboard.h"

int main() {
    Team arsenal("Arsenal");
    Team chelsea("Chelsea");

    UserFavorites favs;
    favs.addFavorite(&arsenal);
    favs.addFavorite(&chelsea);

    DataManager dm("fixtures.csv");
    std::vector<Match> dummyMatches;
    std::vector<Match> loadedMatches = dm.loadMatchesFromCsv("fixtures.csv", dummyMatches);

    const std::string leagueName = loadedMatches.empty()
        ? "League"
        : loadedMatches.front().getLeagueName();
    League league(leagueName);
    Dashboard dashboard(&league, &favs, &loadedMatches);
    dashboard.showMenu();

    return 0;
}