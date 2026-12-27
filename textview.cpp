#include "textview.h"
#include "game.h"

#include <string>
#include<vector>

namespace mazerunner{
namespace{
constexpr char kWallSymbol = '#';
constexpr char kFloorSymbol = '.';
constexpr char kTreasureSymbol = 'T';
constexpr char kEnemySymbol = 'E';
constexpr char kExitSymbol = 'X';
constexpr char kPlayerSymbol = 'P';

std::vector<std::string> buildPicture(const Game& game){
    const Maze& maze = game.maze();
    std::vector<std::string>picture(maze.rows(), std::string(maze.cols(),kWallSymbol));
    for (int r = 0; r<maze.rows();++r){
        for (int c=0;c<maze.cols();++c){
            if (maze.isWalkable({r,c})){
                picture[r][c] = kFloorSymbol;
            }
        }
    }

    auto place = [&picture](Position pos, char symbol){
        picture[pos.row][pos.col] = symbol;
    };
    place(game.exitPosition(), kExitSymbol);
    for (const Position& treasure: game.treasures()){
        place(treasure,kTreasureSymbol);
    }
    for (const Position& enemy:game.enemyPositions()){
        place(enemy, kEnemySymbol);
    }
    place(game.playerPosition(), kPlayerSymbol);
    return picture;
}
int totalTreasures(const Game& game){
    return game.treasuresCollected()+game.treasuresRemaining();
}
const char* resultName(GameStatus status){
    switch(status){
        case GameStatus::Won:     return "WIN";
        case GameStatus::Lost:    return "LOSS";
        case GameStatus::Playing: return "QUIT";
    }
    return "QUIT";
}

}
TextView::TextView(std::ostream& out):out_(out){}
void TextView::showGame(const Game &game) const{
    for (const std::string& row: buildPicture(game)){
        out_ << row <<'\n';
    }
    out_ <<'\n'
        << "Score: " << game.score()
        << "   Lives: " << game.lives()
        << "   Treasures: " << game.treasuresCollected() << '/' << totalTreasures(game)
        << " (" << game.treasuresRemaining() << " remaining)"
        << "   Turn: " << game.turns() << '\n';
}
void TextView::showFeedback(const StepResult &result) const{
    if(!result.accepted){
        out_<< "You can't move there.\n";
        return;
    }
    if(result.treasureCollected){
        out_<<"You collected a treasure! +"<<kTreasureScore<<" points.\n";
    }
    if(result.livesLost>0){
        out_<<"An enemy caught you! Lives lost: "<<result.livesLost<<".\n";
    }
}

void TextView::showSummary(const Game& game, Mode mode) const {
    out_ << "       GAME OVER\n\n"
         << "Mode: " << modeName(mode) << '\n'
         << "Result: " << resultName(game.status()) << "\n\n"
         << "Score: " << game.score() << '\n'
         << "Treasures collected: " << game.treasuresCollected() << '/'
         << totalTreasures(game) << '\n'
         << "Lives remaining: " << game.lives() << '\n'
         << "Turns: " << game.turns() << '\n';

}
}
