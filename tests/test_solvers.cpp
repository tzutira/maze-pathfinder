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
