#ifndef LOADER_H_
#define LOADER_H_

#include <istream>
#include <stdexcept>
#include <string>

#include "leveldata.h"

namespace mazerunner {
class LevelError: public std::runtime_error{
    public:
        using std::runtime_error::runtime_error;
    };

LevelData loadLevel(std::istream& in);
LevelData loadLevelFromFile(const std::string& filename);
void validateReachability(const LevelData& level);
}
#endif /*Loader_H_ */
