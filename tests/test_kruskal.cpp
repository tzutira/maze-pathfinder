#include "doctest.h"

#include <cstdint>

#include "maze/kruskal_tree.h"
#include "maze/maze_generator.h"

using maze::KruskalTree;
using maze::Maze;
using maze::MazeGenerator;

TEST_CASE("T-01 Kruskal: generates a spanning tree") {
    const KruskalTree tree;
    const MazeGenerator generator(tree);
    const int sizes[][2] = {{1, 1}, {1, 7}, {7, 1}, {2, 2}, {3, 3}, {5, 4}, {20, 20}};
    for (const auto& size : sizes) {
        for (std::uint32_t seed = 0; seed < 20; ++seed) {
            CAPTURE(size[0]);
            CAPTURE(size[1]);
            CAPTURE(seed);
            const Maze grid = generator.generate(size[0], size[1], seed);
            CHECK(grid.totalPassages() == size[0] * size[1] - 1);
            CHECK(grid.isSpanningTree());
        }
    }
}

TEST_CASE("T-01 Kruskal: seed fixes the selected passages") {
    const KruskalTree tree;
    const MazeGenerator generator(tree);
    for (int repeat = 0; repeat < 2; ++repeat) {
        const Maze grid = generator.generate(2, 2, 42);
        CHECK(grid.hasPassage({0, 0}, {1, 0}));
        CHECK(grid.hasPassage({0, 0}, {0, 1}));
        CHECK(grid.hasPassage({0, 1}, {1, 1}));
        CHECK_FALSE(grid.hasPassage({1, 0}, {1, 1}));
    }
    const Maze different = generator.generate(2, 2, 1);
    CHECK(different.hasPassage({1, 0}, {1, 1}));
    CHECK_FALSE(different.hasPassage({0, 0}, {0, 1}));
}
