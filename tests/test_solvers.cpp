#include "doctest.h"
#include "maze/astar_solver.h"
#include "maze/bfs_solver.h"
#include <stdexcept>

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

#include "maze/dfs_tree.h"
#include "maze/maze_generator.h"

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
