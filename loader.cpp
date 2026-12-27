#include "loader.h"
#include "leveldata.h"
#include "maze.h"
#include "pos.h"

#include <array>
#include <fstream>
#include <queue>
#include <string>
#include <vector>


namespace mazerunner{
namespace{
    std::vector<std::string> readLines(std::istream& in){
        std::vector<std::string> lines;
        std:: string line;
        while (std::getline(in, line)){
            if(!line.empty()&&line.back()=='\r'){
                line.pop_back();
            }
            lines.push_back(line);
        }
        while (!lines.empty()&&lines.back().empty()){
            lines.pop_back();
        }
        return lines;
    }
void checkDimensions(const std::vector<std::string>& lines){
    if (lines.empty()){
        throw LevelError("Maze file is empty");
    }
    const int rowCount = static_cast<int>(lines.size());
    if (rowCount !=kMazeSize){
        throw LevelError("Maze must have"+std::to_string(kMazeSize)+"rows but has"+std::to_string(rowCount));
    }
    for (int r=0; r<rowCount; ++r){
        const int length = static_cast<int>(lines[r].size());
        if (length != kMazeSize){
            throw LevelError("Row " +std::to_string(r+1)+" must have "+std::to_string(kMazeSize)+" columns but has "+std::to_string(length));
        }
    }

}

void checkCount(const std::string& name, int found, int expected){
    if (found!=expected){
        throw LevelError("Expected"+std::to_string(expected)+" "+name+"but found"+std::to_string(found));
    }
}
LevelData parselines(const std::vector<std::string>& lines){
    Maze::Grid grid{};
    Position player{-1,-1};
    Position exit{-1,-1};
    int playerCount = 0;
    int exitcount = 0;
    std::vector<Position>enemies;
    std::vector<Position>treasures;

    for (int r=0; r<kMazeSize; ++r){
        for(int c = 0; c<kMazeSize; ++c){
            const Position pos{r,c};
            const char symbol = lines[r][c];
            switch (symbol){
                case '#':
                    grid[r][c] = Cell::Filled;
                    break;
                case '.':
                    grid[r][c] = Cell::Unfilled;
                    break;
                case 'P':
                    grid[r][c] = Cell::Unfilled;
                    player = pos;
                    ++playerCount;
                    break;
                case 'T':
                    grid[r][c] = Cell::Unfilled;
                    treasures.push_back(pos);
                    break;
                case 'E':
                    grid[r][c] = Cell::Unfilled;
                    enemies.push_back(pos);
                    break;
                case 'X':
                    grid[r][c] = Cell::Unfilled;
                    exit = pos;
                    ++exitcount;
                    break;
                default:
                    throw LevelError(std::string("Unknown symbol '")+symbol+"' at row "+std::to_string(r+1)+", column "+std::to_string(c+1));

            }
        }
    }
checkCount("player start (P)", playerCount, kPlayerCount);
checkCount("treasures (T)", static_cast<int>(treasures.size()), kTreasureCount);
checkCount("enemies (E)", static_cast<int>(enemies.size()), kEnemyCount);
checkCount("exits (X)", exitcount, kExitCount);

return LevelData{Maze(grid), player, enemies, treasures, exit};
}
}
void validateReachability(const LevelData &level){
    std::array<std::array<bool, kMazeSize>, kMazeSize> visited{};
    std::queue<Position> frontier;

    visited[level.playerStart.row][level.playerStart.col] = true;
    frontier.push(level.playerStart);

    const std::array<Direction, 4>directions = {
        Direction::Up, Direction::Down, Direction::Left, Direction::Right};
    while (!frontier.empty()){
        const Position current = frontier.front();
        frontier.pop();
        for (Direction dir: directions){
            const Position next = positionAhead(current, dir);
            if (level.maze.isWalkable(next)&&!visited[next.row][next.col]){
                visited[next.row][next.col] = true;
                frontier.push(next);
            }
        }
    }
    for (const Position& t: level.treasures){
        if (!visited[t.row][t.col]){
            throw LevelError("Treasure at row "+std::to_string(t.row+1)+", column "+std::to_string(t.col+1)+" cannot be reached from the player start");
        }
    }
    if (!visited[level.exit.row][level.exit.col]){
        throw LevelError("The exit cannot be reached from the player start");
    }


}
LevelData loadLevel(std::istream& in){
    const std::vector<std::string> lines = readLines(in);
    checkDimensions(lines);
    LevelData level = parselines(lines);
    validateReachability(level);
    return level;
}
LevelData loadLevelFromFile(const std::string& filename){
    std::ifstream file(filename);
    if (!file){
        throw LevelError("Cannot open maze file '"+filename+"'");
    }
    return loadLevel(file);
}
}
