#include "maze/maze_generator.h"

#include <stdexcept>
#include <string>

#include "maze/random.h"

namespace maze {

Maze MazeGenerator::generate(int width, int height, std::uint32_t seed) const {
    Maze maze(width, height);  // проверяет размер и бросает std::invalid_argument
    Random rng(seed);

    const std::vector<Edge> edges = tree_.selectEdges(maze, rng);
    for (const Edge& e : edges) {
        maze.openPassage(e.a, e.b);  // несоседние клетки -> std::invalid_argument
    }

    // Страховка от ошибок в стратегии: без неё сломанный алгоритм
    // молча выдал бы лабиринт с циклом или с недостижимой областью.
    if (static_cast<int>(edges.size()) != maze.cellCount() - 1 || !maze.isSpanningTree()) {
        throw std::logic_error("MazeGenerator: strategy '" + tree_.name() +
                               "' did not produce a spanning tree (" +
                               std::to_string(edges.size()) + " edges for " +
                               std::to_string(maze.cellCount()) + " cells)");
    }
    return maze;
}

}  // namespace maze
