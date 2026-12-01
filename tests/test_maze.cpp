// Тесты модели лабиринта (Участник 1).
// В maze_tests должен быть ровно один файл с DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN —
// в каркасе это tests/test_main.cpp; здесь только TEST_CASE.
#include "doctest.h"

#include <stdexcept>

#include "maze/maze.h"

using maze::Cell;
using maze::Maze;

TEST_CASE("Maze: new field has all walls closed") {
    Maze m(4, 3);
    CHECK(m.width() == 4);
    CHECK(m.height() == 3);
    CHECK(m.cellCount() == 12);
    CHECK(m.totalPassages() == 0);
    for (int i = 0; i < m.cellCount(); ++i) {
        CHECK(m.neighbors(m.cellAt(i)).empty());
        CHECK(m.passageCount(m.cellAt(i)) == 0);
    }
}

TEST_CASE("Maze: invalid size is rejected") {
    CHECK_THROWS_AS(Maze(0, 5), std::invalid_argument);
    CHECK_THROWS_AS(Maze(5, 0), std::invalid_argument);
    CHECK_THROWS_AS(Maze(-1, -1), std::invalid_argument);
    CHECK_NOTHROW(Maze(1, 1));
}

TEST_CASE("Maze: passages are symmetric") {
    Maze m(3, 3);
    const Cell center{1, 1};

    SUBCASE("horizontal, opened left to right") {
        m.openPassage(center, Cell{2, 1});
        CHECK(m.hasPassage(center, Cell{2, 1}));
        CHECK(m.hasPassage(Cell{2, 1}, center));
    }
    SUBCASE("horizontal, opened right to left") {
        m.openPassage(center, Cell{0, 1});
        CHECK(m.hasPassage(Cell{0, 1}, center));
        CHECK(m.hasPassage(center, Cell{0, 1}));
    }
    SUBCASE("vertical, opened top to bottom") {
        m.openPassage(center, Cell{1, 2});
        CHECK(m.hasPassage(Cell{1, 2}, center));
        CHECK(m.hasPassage(center, Cell{1, 2}));
    }
    SUBCASE("vertical, opened bottom to top") {
        m.openPassage(center, Cell{1, 0});
        CHECK(m.hasPassage(Cell{1, 0}, center));
        CHECK(m.hasPassage(center, Cell{1, 0}));
    }
    CHECK(m.totalPassages() == 1);
}

TEST_CASE("Maze: symmetry holds for every pair after opening everything") {
    Maze m(5, 4);
    for (int i = 0; i < m.cellCount(); ++i) {
        for (const Cell& n : m.gridNeighbors(m.cellAt(i))) {
            m.openPassage(m.cellAt(i), n);
        }
    }
    for (int i = 0; i < m.cellCount(); ++i) {
        const Cell a = m.cellAt(i);
        for (const Cell& b : m.gridNeighbors(a)) {
            CHECK(m.hasPassage(a, b) == m.hasPassage(b, a));
        }
    }
    // Все внутренние стены: (w-1)*h горизонтальных проходов + w*(h-1) вертикальных.
    CHECK(m.totalPassages() == 4 * 4 + 5 * 3);
}

TEST_CASE("Maze: opening a passage does not affect other walls") {
    Maze m(3, 3);
    m.openPassage(Cell{0, 0}, Cell{1, 0});
    CHECK_FALSE(m.hasPassage(Cell{0, 0}, Cell{0, 1}));
    CHECK_FALSE(m.hasPassage(Cell{1, 0}, Cell{2, 0}));
    CHECK_FALSE(m.hasPassage(Cell{1, 0}, Cell{1, 1}));
    CHECK(m.passageCount(Cell{0, 0}) == 1);
    CHECK(m.passageCount(Cell{1, 0}) == 1);
}

TEST_CASE("Maze: non-adjacent cells") {
    Maze m(3, 3);
    // Диагональ, через клетку, сама с собой, за границей поля.
    CHECK_THROWS_AS(m.openPassage(Cell{0, 0}, Cell{1, 1}), std::invalid_argument);
    CHECK_THROWS_AS(m.openPassage(Cell{0, 0}, Cell{2, 0}), std::invalid_argument);
    CHECK_THROWS_AS(m.openPassage(Cell{1, 1}, Cell{1, 1}), std::invalid_argument);
    CHECK_THROWS_AS(m.openPassage(Cell{2, 0}, Cell{3, 0}), std::invalid_argument);
    CHECK_THROWS_AS(m.openPassage(Cell{0, 0}, Cell{0, -1}), std::invalid_argument);
    CHECK_FALSE(m.hasPassage(Cell{0, 0}, Cell{1, 1}));
    CHECK_FALSE(m.hasPassage(Cell{2, 0}, Cell{3, 0}));
}

TEST_CASE("Maze: neighbor order is fixed (up, right, down, left)") {
    Maze m(3, 3);
    const Cell c{1, 1};
    const auto grid = m.gridNeighbors(c);
    REQUIRE(grid.size() == 4);
    CHECK(grid[0] == Cell{1, 0});
    CHECK(grid[1] == Cell{2, 1});
    CHECK(grid[2] == Cell{1, 2});
    CHECK(grid[3] == Cell{0, 1});

    // Открываем в «неправильном» порядке — neighbors всё равно в фиксированном.
    m.openPassage(c, Cell{0, 1});
    m.openPassage(c, Cell{1, 0});
    const auto open = m.neighbors(c);
    REQUIRE(open.size() == 2);
    CHECK(open[0] == Cell{1, 0});
    CHECK(open[1] == Cell{0, 1});
}

TEST_CASE("Maze: corners and edges have fewer grid neighbors") {
    Maze m(3, 2);
    CHECK(m.gridNeighbors(Cell{0, 0}).size() == 2);
    CHECK(m.gridNeighbors(Cell{1, 0}).size() == 3);
    CHECK(m.gridNeighbors(Cell{2, 1}).size() == 2);

    Maze single(1, 1);
    CHECK(single.gridNeighbors(Cell{0, 0}).empty());
}

TEST_CASE("Maze: index and cellAt are inverse") {
    Maze m(7, 3);
    for (int i = 0; i < m.cellCount(); ++i) {
        CHECK(m.index(m.cellAt(i)) == i);
    }
    CHECK(m.cellAt(0) == Cell{0, 0});
    CHECK(m.cellAt(6) == Cell{6, 0});
    CHECK(m.cellAt(7) == Cell{0, 1});
}
