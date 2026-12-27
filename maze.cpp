#include "maze.h"

namespace mazerunner {

Maze::Maze(const Grid& grid): grid_(grid){}
int Maze::rows() const {return kMazeSize;}
int Maze::cols() const {return kMazeSize;}

bool Maze::isInBounds(Position pos) const{
    return pos.row>=0&&pos.row<rows()&&pos.col>=0&&pos.col<cols();
}

Cell Maze::cellAt(Position pos) const {
    if(!isInBounds(pos)){
        return Cell::Filled;

    }
    return grid_[pos.row][pos.col];
}
bool Maze::isWalkable(Position pos) const{
    return cellAt(pos)==Cell::Unfilled;
}

}
