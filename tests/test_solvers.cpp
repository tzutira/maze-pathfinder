#include "doctest.h"
#include "maze/astar_solver.h"
#include "maze/bfs_solver.h"
#include "maze/dfs_tree.h"
#include "maze/maze_generator.h"
#include "maze/random.h"
#include <cstdint>
#include <stdexcept>
#include <vector>

using namespace maze;

TEST_CASE("Both solvers choose the shortest open route") {
    Maze maze(3, 3);
    const Path direct{{0, 0}, {1, 0}, {2, 0}};
    const Path detour{{0, 0}, {0, 1}, {1, 1}, {2, 1}, {2, 0}};
    for (const Path* route : {&direct, &detour}) {
        for (std::size_t i = 1; i < route->size(); ++i) {
            maze.openPassage((*route)[i - 1], (*route)[i]);
        }
    }
    BfsSolver bfs;
    AStarSolver astar;
    const ISolver* solvers[] = {&bfs, &astar};
    for (auto solver : solvers) {
        CHECK(solver->solve(maze, direct.front(), direct.back()) == direct);
        CHECK(solver->solve(maze, {0, 0}, {0, 0}) == Path{direct.front()});
        CHECK(solver->solve(maze, {0, 0}, {0, 2}).empty());
        CHECK_THROWS_AS(solver->solve(maze, {-1, 0}, {0, 0}), std::invalid_argument);
        CHECK_THROWS_AS(solver->solve(maze, {0, 0}, {3, 0}), std::invalid_argument);
    }
}


TEST_CASE("T-02: both solvers choose one step over five") {
    Maze maze(3, 2);
    Path ring{{0,0}, {1,0}, {2,0}, {2,1}, {1,1}, {0,1}, {0,0}};
    for (std::size_t i = 1; i < ring.size(); ++i) maze.openPassage(ring[i-1], ring[i]);
    // В спецификации цель (строка 1, столбец 0).
    const Cell goal{0, 1};
    Path direct{ring[0], goal};
    CHECK(BfsSolver().solve(maze, ring[0], goal) == direct);
    CHECK(AStarSolver().solve(maze, ring[0], goal) == direct);
}

TEST_CASE("T-03: DFS routes use open passages and agree in length") {
    DfsTree tree;
    for (auto seed : {0, 1, 42}) {
        auto grid = MazeGenerator(tree).generate(10, 8, seed);
        Cell start{0,0}, goal{9,7};
        auto bfs = BfsSolver().solve(grid, start, goal);
        auto astar = AStarSolver().solve(grid, start, goal);
        CHECK(bfs.size() == astar.size());
        for (auto path : {&bfs, &astar}) {
            REQUIRE_FALSE(path->empty());
            CHECK(path->front() == start);
            CHECK(path->back() == goal);
            for (std::size_t i = 1; i < path->size(); ++i)
                CHECK(grid.hasPassage((*path)[i-1], (*path)[i]));
        }
    }
}

// ---------------------------------------------------------------------------
// Расширенные проверки Т-03: больше размеров и seed, произвольные пары клеток,
// кратчайший путь A* на лабиринтах с циклами.
// ---------------------------------------------------------------------------

namespace {

// Маршрут корректен: начинается в start, заканчивается в goal,
// каждый шаг идёт через открытый проход, клетки не повторяются.
bool isValidRoute(const Maze& maze, const Path& path, Cell start, Cell goal) {
    if (path.empty() || path.front() != start || path.back() != goal) return false;
    std::vector<char> seen(static_cast<std::size_t>(maze.cellCount()), 0);
    for (std::size_t i = 0; i < path.size(); ++i) {
        const auto idx = static_cast<std::size_t>(maze.index(path[i]));
        if (seen[idx]) return false;
        seen[idx] = 1;
        if (i > 0 && !maze.hasPassage(path[i - 1], path[i])) return false;
    }
    return true;
}

}  // namespace

TEST_CASE("Solvers: on a fully open field the path length equals the Manhattan distance") {
    // Без стен кратчайший путь = |dx| + |dy|. Проверяет, что A* не останавливается раньше времени.
    Maze maze(5, 5);
    for (int i = 0; i < maze.cellCount(); ++i) {
        for (const Cell& n : maze.gridNeighbors(maze.cellAt(i))) {
            maze.openPassage(maze.cellAt(i), n);
        }
    }
    BfsSolver bfs;
    AStarSolver astar;
    const Path a = bfs.solve(maze, {0, 0}, {4, 4});
    const Path b = astar.solve(maze, {0, 0}, {4, 4});
    CHECK(a.size() == 9);
    CHECK(b.size() == 9);
    CHECK(isValidRoute(maze, a, {0, 0}, {4, 4}));
    CHECK(isValidRoute(maze, b, {0, 0}, {4, 4}));
}

TEST_CASE("T-03 extended: every generator-solver pair finds the same valid route") {
    // Пары генератор–решатель. Когда появится KruskalTree (Участник 3),
    // добавить его в generators — тогда будут проверены все четыре пары.
    DfsTree dfs;
    const ISpanningTree* generators[] = {&dfs};
    BfsSolver bfs;
    AStarSolver astar;

    const int sizes[][2] = {{1, 1}, {1, 7}, {7, 1}, {2, 2}, {10, 10}, {37, 13}, {50, 50}};
    for (const ISpanningTree* tree : generators) {
        const MazeGenerator gen(*tree);
        for (const auto& size : sizes) {
            for (std::uint32_t seed = 0; seed < 20; ++seed) {
                CAPTURE(tree->name());
                CAPTURE(size[0]);
                CAPTURE(size[1]);
                CAPTURE(seed);
                const Maze maze = gen.generate(size[0], size[1], seed);
                const Cell start{0, 0};
                const Cell goal{size[0] - 1, size[1] - 1};

                const Path byBfs = bfs.solve(maze, start, goal);
                const Path byAStar = astar.solve(maze, start, goal);
                CHECK(isValidRoute(maze, byBfs, start, goal));
                CHECK(isValidRoute(maze, byAStar, start, goal));
                // В остовном дереве путь между клетками единственный (ФТ-02),
                // поэтому оба решателя обязаны вернуть один и тот же маршрут.
                CHECK(byBfs == byAStar);
            }
        }
    }
}

TEST_CASE("T-03 extended: solvers agree between arbitrary cells, not only the corners") {
    // Старт и финиш в ISolver — параметры: тесты и метрики ищут пути между любыми клетками.
    DfsTree dfs;
    const Maze maze = MazeGenerator(dfs).generate(15, 11, 2024);
    BfsSolver bfs;
    AStarSolver astar;
    for (int a = 0; a < maze.cellCount(); a += 7) {
        for (int b = 0; b < maze.cellCount(); b += 11) {
            const Cell start = maze.cellAt(a);
            const Cell goal = maze.cellAt(b);
            const Path p = bfs.solve(maze, start, goal);
            CHECK(isValidRoute(maze, p, start, goal));
            CHECK(p == astar.solve(maze, start, goal));
        }
    }
}

TEST_CASE("T-03 extended: A* finds a shortest path on mazes with cycles (BFS is the reference)") {
    // В дереве путь единственный, поэтому ошибку A* (например, недопустимую эвристику)
    // там не видно. Пробиваем в лабиринте лишние стены, чтобы появились циклы,
    // и сравниваем длину пути A* с BFS, который всегда даёт кратчайший.
    DfsTree dfs;
    BfsSolver bfs;
    AStarSolver astar;
    for (std::uint32_t seed = 0; seed < 10; ++seed) {
        Maze maze = MazeGenerator(dfs).generate(20, 20, seed);
        Random rng(seed + 1000);
        for (int k = 0; k < 60; ++k) {
            const Cell c = maze.cellAt(rng.nextIndex(maze.cellCount()));
            const auto around = maze.gridNeighbors(c);
            maze.openPassage(c, around[static_cast<std::size_t>(rng.nextIndex(static_cast<int>(around.size())))]);
        }
        for (int a = 0; a < maze.cellCount(); a += 13) {
            for (int b = 0; b < maze.cellCount(); b += 17) {
                CAPTURE(seed);
                CAPTURE(a);
                CAPTURE(b);
                const Cell start = maze.cellAt(a);
                const Cell goal = maze.cellAt(b);
                const Path reference = bfs.solve(maze, start, goal);
                const Path found = astar.solve(maze, start, goal);
                CHECK(isValidRoute(maze, found, start, goal));
                CHECK(found.size() == reference.size());
            }
        }
    }
}
