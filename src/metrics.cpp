#include "maze/metrics.h"

#include <cstddef>
#include <queue>
#include <stdexcept>

namespace maze {

MazeMetrics analyze(const Maze& maze, Cell start, Cell goal) {
    if (!maze.contains(start) || !maze.contains(goal)) {
        throw std::invalid_argument("analyze: start and goal must be inside the maze");
    }

    MazeMetrics metrics;
    const int count = maze.cellCount();
    std::vector<int> distance(count, -1);
    std::queue<Cell> pending;
    pending.push(start);
    distance[maze.index(start)] = 0;

    while (!pending.empty()) {
        const Cell cell = pending.front();
        pending.pop();
        const int level = distance[maze.index(cell)];
        const auto levelIndex = static_cast<std::size_t>(level);
        if (levelIndex == metrics.levelWidths.size()) {
            metrics.levelWidths.push_back(0);
        }
        ++metrics.levelWidths[levelIndex];

        for (const Cell neighbor : maze.neighbors(cell)) {
            int& neighborDistance = distance[maze.index(neighbor)];
            if (neighborDistance == -1) {
                neighborDistance = level + 1;
                pending.push(neighbor);
            }
        }
    }

    metrics.length = distance[maze.index(goal)];
    if (metrics.length == -1) {
        throw std::invalid_argument("analyze: goal is unreachable");
    }

    for (int index = 0; index < count; ++index) {
        const Cell cell = maze.cellAt(index);
        const int degree = maze.passageCount(cell);
        if (degree == 1 && cell != start && cell != goal) {
            ++metrics.deadEnds;
        } else if (degree >= 3) {
            ++metrics.branches;
        }
    }

    metrics.offPathFraction = (count - (metrics.length + 1)) / static_cast<double>(count);
    metrics.complexity = (metrics.deadEnds + metrics.branches) / static_cast<double>(count);
    return metrics;
}

}  // namespace maze
