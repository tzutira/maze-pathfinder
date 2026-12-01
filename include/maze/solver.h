#pragma once
#include "maze/maze.h"

namespace maze {
class ISolver {
public:
    virtual ~ISolver() = default;
    // Пустой путь означает недостижимую цель. Координаты должны лежать в поле.
    virtual Path solve(const Maze& maze, Cell start, Cell goal) const = 0;
};
}
