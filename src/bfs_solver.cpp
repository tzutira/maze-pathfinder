#include "maze/bfs_solver.h"
#include "solver_path.h"
#include <queue>

namespace maze {
Path BfsSolver::solve(const Maze& maze, Cell start, Cell goal) const {
    detail::validate(maze, start, goal);
    const int first = maze.index(start);
    std::vector<int> parent(maze.cellCount(), -1);
    parent[first] = first;
    std::queue<int> queue;
    queue.push(first);
    while (!queue.empty()) {
        int current = queue.front();
        queue.pop();
        if (current == maze.index(goal)) return detail::restore(maze, parent, current);
        for (Cell cell : maze.neighbors(maze.cellAt(current))) {
            int next = maze.index(cell);
            if (parent[next] >= 0) continue;
            queue.push(next);
            parent[next] = current;
        }
    }
    return {};
}
}
