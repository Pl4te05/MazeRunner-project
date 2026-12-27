#include <iostream>
#include <memory>
#include <optional>
#include <string>

#include "game.h"
#include "gameloop.h"
#include "input.h"
#include "loader.h"
#include "mode.h"
#include "movesource.h"
#include "textview.h"
#include "aimovesource.h"
#include <chrono>


using namespace mazerunner;

namespace{
    constexpr const char* kDefaultMazeFile = "maze.txt";
std::unique_ptr<MoveSource>createMoveSource(Mode mode){
    switch (mode){
        case Mode::Human:
            return std::make_unique<HumanMoveSource>(std::cin, std::cout);
        case Mode::Ai:
            return std::make_unique<AiMoveSource>(std::chrono::milliseconds(150));
    }
    return nullptr;
}
int playSession(Game& game){
    const std::optional<Mode> mode = promptForMode(std::cin, std::cout);
    if (!mode){
        std::cout<<"\nNo mode chosen. Goodbye.\n";
        return 0;
    }
    std::unique_ptr<MoveSource> moves = createMoveSource(*mode);
    if (!moves){
        std::cerr<<"That mode is not available yet.\n";
        return 1;
    }
    const TextView view(std::cout);
    runGame(game, *moves, view);

    std::cout<<'\n';
    view.showSummary(game,*mode);
    return 0;
}
}

int main(int argc, char* argv[]){
    const std::string mazeFile = (argc>1)?argv[1]:kDefaultMazeFile;

    try{
        Game game(loadLevelFromFile(mazeFile));
        return playSession(game);
    } catch (const LevelError& error){
        std::cerr<<"Error: "<<error.what()<<'\n';
    }
}
