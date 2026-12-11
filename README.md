# Main-Project
classDiagram
    class Match{
        -Team* homeTeam
        -Team* awayTeam
        -int homeGoals
        -int awayGoals
        -string status
        -string leagueName
        +Match(Team* home, Team* away, int hGoals, int aGoals, string stat, string league)
        +getHomeTeam() Team*
        +getAwayTeam() Team*
        +getHomeGoals() int
        +getAwayGoals() int
        +getStatus() string
        +getLeagueName() string
        +isFinished() bool
        +displayMatch() void
    }
     
     class Team{
        -string name
        -int matchesPlayed
        -int wins
        -int draws
        -int losses
        -int goalsFor
        -int goalsAgainst
        +Team(string teamName)
        +getName() string
        +getPoints() int
        +getGoalDifference() int
        +getMatchesPlayed() int
        +recordMatchResult(int scored, int conceded) void
        +displayStats() void
     }

     class League{
        -string name
        -vector~Match~ matches
        -vector~Team~ standings
        +League(string leagueName)
        +getName() string
        +getMatches() vector~Match~
        +addMatch(Match m) void
        +calculateStandings(vector~Match~ matchList) vector~StandingsEntry~
        +updateStandings() void
        +sortStandingsByPoints() void
        +displayMatches() void
        +displayStandings() void
     }

     class StandingsEntry{
        +string teamName
        +int played
        +int wins
        +int draws
        +int losses
        +int goalsFor
        +int goalsAgainst
        +int goalDifference
        +int points
        +updateFromMatch(Match match) void
     }

     class UserFavorites {
        -vector~string~favoriteTeams
        -Team* primaryFavorite
        +UserFavorites()
        +addFavorite(Team* team) void
        +removeFavorite(Team* teamName) void
        +setPrimaryFavorite(Team* team) void
        +isFavorite(Team* team) bool
        +getPrimaryFavorite() Team*
        +filterFavoriteMatches(vector~Match~ allMatches) vector~Match~
    }

    class DataManager {
        -string csvFilePath
        +DataManager(string filePath)
        +loadMatchesFromCsv(string filePath, vector~Match~& teams) vector~Match~
        +saveFavoritesToCsv(string filePath, UserFavorites favs) bool
        +loadFavoritesFromFile(string filePath, vector~Team~& teams, UserFavorites& favs) bool
    }
    class Dashboard {
        -League* league 
        -UserFavorites* favorites
        +Dashboard(League* targetLeague, UserFavorites* userFavs)
        +showMenu() void
        +showOverview() void
        +showStandings() void
        +showFavoritesMatches() void
    }

    League "1" *-- "many" Match : contains
    League "1" *-- "many" Team : owns standings
    Match --> "2" Team : points to home and away
    UserFavorites o-- "many" Team : points to favorites
    DataManager ..> Match : builds from CSV
    DataManager ..> UserFavorites : loads and saves CSV
    Dashboard --> League : displays
    Dashboard --> UserFavorites : displays