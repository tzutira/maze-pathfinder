#pragma once

#include <vector>

#include "maze/maze.h"

namespace maze {

struct MazeMetrics {
    int deadEnds = 0;
    int branches = 0;
    int length = 0;  // Число шагов от старта до финиша.
    double offPathFraction = 0;
    double complexity = 0;
    std::vector<int> levelWidths;  // levelWidths[k] — число клеток на расстоянии k от старта.
};

// Вычисляет ФТ-06. Бросает std::invalid_argument, если координаты вне поля
// или финиш недостижим.
MazeMetrics analyze(const Maze& maze, Cell start, Cell goal);

}  // namespace maze
