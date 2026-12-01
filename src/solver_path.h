#pragma once
#include "maze/maze.h"
#include <algorithm>
#include <stdexcept>
#include <vector>

namespace maze::detail {
inline void validate(const Maze& maze, Cell start, Cell goal) {
    if (!maze.contains(start) || !maze.contains(goal)) {
        throw std::invalid_argument("Solver endpoint outside maze");
    }
}

inline Path restore(const Maze& maze, const std::vector<int>& parent, int current) {
    Path path;
    while (true) {
        path.push_back(maze.cellAt(current));
        if (current == parent[current]) break;
        current = parent[current];
    }
    std::reverse(path.begin(), path.end());
    return path;
}
}
