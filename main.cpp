#include "UserFavorites.h"
#include "Team.h"
#include "Dashboard.h"

int main() {
    Team arsenal("Arsenal");
    Team chelsea("Chelsea");

    UserFavorites favs;
    favs.addFavorite(&arsenal);
    favs.addFavorite(&chelsea);

    Dashboard dashboard(nullptr, &favs);
    dashboard.showMenu();

    return 0;
    
}