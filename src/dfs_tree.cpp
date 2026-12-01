#include "maze/dfs_tree.h"

namespace maze {

std::vector<Edge> DfsTree::selectEdges(const Maze& grid, Random& rng) const {
    const int n = grid.cellCount();
    std::vector<Edge> edges;
    edges.reserve(static_cast<std::size_t>(n - 1));

    std::vector<char> visited(static_cast<std::size_t>(n), 0);
    std::vector<Cell> stack;  // путь от начальной клетки до текущей
    stack.reserve(static_cast<std::size_t>(n));

    const Cell start{0, 0};
    visited[static_cast<std::size_t>(grid.index(start))] = 1;
    stack.push_back(start);

    std::vector<Cell> candidates;
    candidates.reserve(4);

    while (!stack.empty()) {
        const Cell current = stack.back();

        // Непосещённые соседи в фиксированном порядке (вверх, вправо, вниз, влево):
        // иначе один и тот же seed мог бы дать разные карты.
        candidates.clear();
        for (const Cell& next : grid.gridNeighbors(current)) {
            if (!visited[static_cast<std::size_t>(grid.index(next))]) {
                candidates.push_back(next);
            }
        }

        if (candidates.empty()) {
            stack.pop_back();  // тупик: возвращаемся назад
            continue;
        }

        const Cell next = candidates[static_cast<std::size_t>(
            rng.nextIndex(static_cast<int>(candidates.size())))];
        visited[static_cast<std::size_t>(grid.index(next))] = 1;
        edges.push_back({current, next});
        stack.push_back(next);
    }
    return edges;
}

}  // namespace maze
