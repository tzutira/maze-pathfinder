// Т-01 для DFS и Т-04 (вырожденные поля). Участник 1.
#include "doctest.h"

#include <string>

#include "maze/dfs_tree.h"
#include "maze/maze_generator.h"

using maze::Cell;
using maze::DfsTree;
using maze::Maze;
using maze::MazeGenerator;

namespace {

// Отпечаток карты: для каждой клетки 'R' — открыт проход вправо, 'D' — вниз, '.' — стена.
// Две карты равны тогда и только тогда, когда равны их отпечатки.
std::string signature(const Maze& m) {
    std::string s;
    for (int i = 0; i < m.cellCount(); ++i) {
        const Cell c = m.cellAt(i);
        s += m.hasPassage(c, Cell{c.x + 1, c.y}) ? 'R' : '.';
        s += m.hasPassage(c, Cell{c.x, c.y + 1}) ? 'D' : '.';
    }
    return s;
}

int countDeadEnds(const Maze& m) {
    int count = 0;
    for (int i = 0; i < m.cellCount(); ++i) {
        if (m.passageCount(m.cellAt(i)) == 1) ++count;
    }
    return count;
}

}  // namespace

TEST_CASE("T-01 DFS: every generated maze is a spanning tree") {
    DfsTree dfs;
    MazeGenerator gen(dfs);
    const int sizes[][2] = {{2, 2}, {3, 3}, {5, 4}, {4, 5}, {10, 10}, {20, 20}, {37, 13}};
    for (const auto& size : sizes) {
        for (std::uint32_t seed = 0; seed < 50; ++seed) {
            CAPTURE(size[0]);
            CAPTURE(size[1]);
            CAPTURE(seed);
            const Maze m = gen.generate(size[0], size[1], seed);
            // Связный и без циклов -> ровно N - 1 проходов.
            CHECK(m.totalPassages() == m.cellCount() - 1);
            CHECK(m.isSpanningTree());
        }
    }
}

TEST_CASE("T-01 DFS: 3x3 has 9 cells and 8 passages") {
    DfsTree dfs;
    const Maze m = MazeGenerator(dfs).generate(3, 3, 42);
    CHECK(m.cellCount() == 9);
    CHECK(m.totalPassages() == 8);
}

TEST_CASE("T-01 DFS: same seed gives the same map, different seed a different one") {
    DfsTree dfs;
    MazeGenerator gen(dfs);
    CHECK(signature(gen.generate(15, 10, 42)) == signature(gen.generate(15, 10, 42)));
    CHECK(signature(gen.generate(15, 10, 42)) != signature(gen.generate(15, 10, 43)));
}

TEST_CASE("T-01 DFS: golden map for seed 42 (identical on every compiler)") {
    // Карта 5×4, seed 42:
    // ###########
    // #   #     #
    // ### ### # #
    // # # #   # #
    // # # # ### #
    // # # #   # #
    // # # ### # #
    // #       # #
    // ###########
    // Если на MSVC тест падает — нарушен НФТ-01 (повтор запуска по seed).
    DfsTree dfs;
    const Maze m = MazeGenerator(dfs).generate(5, 4, 42);
    CHECK(signature(m) == "R..DR.RD.D.D.DRD...D.D.DR..D.DR.R.R.....");
}

TEST_CASE("T-01 DFS: large field 200x200 without stack overflow") {
    DfsTree dfs;
    const Maze m = MazeGenerator(dfs).generate(200, 200, 7);
    CHECK(m.cellCount() == 40000);
    CHECK(m.isSpanningTree());
}

TEST_CASE("DFS: few dead ends (long winding corridors)") {
    // Не требование ФТ, а характеристика алгоритма для раздела
    // «как алгоритм влияет на генерацию». У DFS около 10%, у Краскала около 30%.
    DfsTree dfs;
    MazeGenerator gen(dfs);
    int total = 0;
    for (std::uint32_t seed = 0; seed < 100; ++seed) {
        total += countDeadEnds(gen.generate(20, 20, seed));
    }
    const double share = total / (100.0 * 400.0);
    CHECK(share > 0.05);
    CHECK(share < 0.15);
}

TEST_CASE("T-04 DFS: degenerate fields 1x1, 1x7, 7x1") {
    DfsTree dfs;
    MazeGenerator gen(dfs);

    SUBCASE("1x1: one cell, no passages") {
        const Maze m = gen.generate(1, 1, 42);
        CHECK(m.cellCount() == 1);
        CHECK(m.totalPassages() == 0);
        CHECK(m.isSpanningTree());
    }
    SUBCASE("1x7: single column, all vertical passages open") {
        const Maze m = gen.generate(1, 7, 42);
        CHECK(m.totalPassages() == 6);
        CHECK(m.isSpanningTree());
        for (int y = 0; y + 1 < 7; ++y) {
            CHECK(m.hasPassage(Cell{0, y}, Cell{0, y + 1}));
        }
    }
    SUBCASE("7x1: single row, all horizontal passages open") {
        const Maze m = gen.generate(7, 1, 42);
        CHECK(m.totalPassages() == 6);
        CHECK(m.isSpanningTree());
        for (int x = 0; x + 1 < 7; ++x) {
            CHECK(m.hasPassage(Cell{x, 0}, Cell{x + 1, 0}));
        }
    }
    SUBCASE("any seed gives the same corridor") {
        for (std::uint32_t seed = 0; seed < 10; ++seed) {
            CHECK(signature(gen.generate(1, 7, seed)) == signature(gen.generate(1, 7, 0)));
            CHECK(signature(gen.generate(7, 1, seed)) == signature(gen.generate(7, 1, 0)));
        }
    }
}
