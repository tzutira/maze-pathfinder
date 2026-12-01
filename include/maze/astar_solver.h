#pragma once
#include "maze/solver.h"

namespace maze {
class AStarSolver final : public ISolver {
public:
    Path solve(const Maze& maze, Cell start, Cell goal) const override;
};
}
