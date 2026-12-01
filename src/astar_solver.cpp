#include "maze/astar_solver.h"
#include "solver_path.h"
#include <queue>
#include <cstdlib>
#include <functional>
#include <tuple>

namespace maze {
Path AStarSolver::solve(const Maze& maze, Cell start, Cell goal) const {
    detail::validate(maze, start, goal);
    const int first = maze.index(start);
    std::vector<int> parent(maze.cellCount(), -1);
    parent[first] = first;
    auto estimate = [goal](Cell c) {
        return std::abs(c.x - goal.x) + std::abs(c.y - goal.y);
    };
    using Entry = std::tuple<long long, int, int>;  // Оценка, расстояние, индекс
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> queue;
    std::vector<int> distance(maze.cellCount(), -1);
    distance[first] = 0;
    queue.emplace(estimate(start), 0, first);
    while (!queue.empty()) {
        auto [estimateTotal, steps, current] = queue.top();
        queue.pop();
        if (steps != distance[current]) continue;
        if (current == maze.index(goal)) return detail::restore(maze, parent, current);
        for (Cell cell : maze.neighbors(maze.cellAt(current))) {
            int next = maze.index(cell);
            int candidate = steps + 1;
            if (distance[next] >= 0 && distance[next] <= candidate) continue;
            distance[next] = candidate;
            queue.emplace(static_cast<long long>(candidate) + estimate(cell), candidate, next);
            parent[next] = current;
        }
    }
    return {};
}
}
