#ifndef MAZE_H_
#define MAZE_H_
#include "pos.h"
#include<array>
namespace mazerunner {
constexpr int kMazeSize = 20;

enum class Cell {Filled, Unfilled};

class Maze{

    public:
        using Grid = std::array<std::array<Cell, kMazeSize>, kMazeSize>;
        explicit Maze(const Grid& grid);
        int rows() const;
        int cols() const;
        bool isInBounds(Position pos) const;
        Cell cellAt(Position pos) const;
        bool isWalkable(Position pos) const;
    private:
        Grid grid_;
};

}


#endif /*MAZE_H_ */
