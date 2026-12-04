#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <string>
#include <vector>
#include "Match.h"
#include "Team.h"

//Responsibile: handles reading match fixture data from localtext files
// into c++objects and saving user favorite team preferences 

class DataManager {
    private:
        std::string csvFilePath;

    public:
        explicit DataManager(std::string filePath);

        //File operations
        std::vector<Match> loadMatchesFromCsv(const std::string& filePath, std::vector<Match>& teams);
};

#endif //DataManager_h 