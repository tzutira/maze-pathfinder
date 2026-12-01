// Тесты Random и MazeGenerator (Участник 1).
// Стратегии здесь поддельные: проверяется общий код генератора,
// а не DFS или Краскал (их тесты — Т-01 в отдельных файлах).
#include "doctest.h"

#include <stdexcept>
#include <vector>

#include "maze/maze_generator.h"
#include "maze/random.h"

using maze::Cell;
using maze::Edge;
using maze::ISpanningTree;
using maze::Maze;
using maze::MazeGenerator;
using maze::Random;

namespace {

// «Змейка»: проходит строки по очереди, на концах строк спускается вниз.
// Корректное остовное дерево без единой развилки. Пригодится и для теста метрик (S = 0).
class SnakeTree : public ISpanningTree {
public:
    std::string name() const override { return "snake"; }
    std::vector<Edge> selectEdges(const Maze& grid, Random&) const override {
        std::vector<Edge> edges;
        for (int y = 0; y < grid.height(); ++y) {
            for (int x = 0; x + 1 < grid.width(); ++x) {
                edges.push_back({Cell{x, y}, Cell{x + 1, y}});
            }
            if (y + 1 < grid.height()) {
                const int turn = (y % 2 == 0) ? grid.width() - 1 : 0;
                edges.push_back({Cell{turn, y}, Cell{turn, y + 1}});
            }
        }
        return edges;
    }
};

// Запоминает первое число из rng: проверяем, что генератор заводит Random от seed.
class RecordingTree : public SnakeTree {
public:
    mutable std::uint32_t firstValue = 0;
    std::vector<Edge> selectEdges(const Maze& grid, Random& rng) const override {
        firstValue = rng.next();
        return SnakeTree::selectEdges(grid, rng);
    }
};

// Ошибка: лишнее ребро — появляется цикл.
class TooManyEdgesTree : public SnakeTree {
public:
    std::vector<Edge> selectEdges(const Maze& grid, Random& rng) const override {
        auto edges = SnakeTree::selectEdges(grid, rng);
        edges.push_back({Cell{0, 0}, Cell{0, 1}});
        return edges;
    }
};

// Ошибка: рёбер ровно N - 1, но есть цикл и поэтому недостижимая клетка.
// Квадрат 2×2 в левом верхнем углу замкнут, клетка (2,1) отрезана.
class CycleTree : public ISpanningTree {
public:
    std::string name() const override { return "cycle"; }
    std::vector<Edge> selectEdges(const Maze&, Random&) const override {
        return {
            {Cell{0, 0}, Cell{1, 0}}, {Cell{1, 0}, Cell{1, 1}},
            {Cell{1, 1}, Cell{0, 1}}, {Cell{0, 1}, Cell{0, 0}},
            {Cell{1, 0}, Cell{2, 0}},
        };
    }
};

// Ошибка: ребро между несоседними клетками.
class DiagonalTree : public ISpanningTree {
public:
    std::string name() const override { return "diagonal"; }
    std::vector<Edge> selectEdges(const Maze&, Random&) const override {
        return {{Cell{0, 0}, Cell{1, 1}}};
    }
};

}  // namespace

// ---------- Random ----------

TEST_CASE("Random: raw mt19937 output is fixed by the standard") {
    // Первые числа mt19937 для seed 42 — одинаковы в любом компиляторе.
    Random r(42);
    CHECK(r.next() == 1608637542u);
    CHECK(r.next() == 3421126067u);
    CHECK(r.next() == 4083286876u);
}

TEST_CASE("Random: nextIndex and shuffle give golden sequences") {
    // Если на MSVC эти числа другие — карта по seed разойдётся между сборками (НФТ-01).
    Random r(42);
    const std::vector<int> expected{2, 7, 6, 4, 6, 5, 0, 4, 0, 3};
    for (int value : expected) {
        CHECK(r.nextIndex(10) == value);
    }

    Random s(7);
    std::vector<int> v{0, 1, 2, 3, 4, 5, 6, 7};
    s.shuffle(v);
    CHECK(v == std::vector<int>{2, 4, 0, 3, 5, 1, 6, 7});
}

TEST_CASE("Random: nextIndex stays in range") {
    Random r(1);
    for (int n : {1, 2, 3, 7, 100, 40000}) {
        for (int i = 0; i < 1000; ++i) {
            const int v = r.nextIndex(n);
            CHECK(v >= 0);
            CHECK(v < n);
        }
    }
}

TEST_CASE("Random: same seed, same sequence; different seed, different sequence") {
    Random a(123), b(123), c(124);
    bool differs = false;
    for (int i = 0; i < 20; ++i) {
        const auto va = a.next();
        CHECK(va == b.next());
        if (va != c.next()) differs = true;
    }
    CHECK(differs);
}

// ---------- MazeGenerator ----------

TEST_CASE("MazeGenerator: builds the maze the strategy chose") {
    SnakeTree snake;
    MazeGenerator gen(snake);
    const Maze m = gen.generate(4, 3, 42);
    CHECK(m.width() == 4);
    CHECK(m.height() == 3);
    CHECK(m.isSpanningTree());
    CHECK(m.totalPassages() == 11);
    // Поворот «змейки» вниз — справа в строке 0, слева в строке 1.
    CHECK(m.hasPassage(Cell{3, 0}, Cell{3, 1}));
    CHECK(m.hasPassage(Cell{0, 1}, Cell{0, 2}));
    CHECK_FALSE(m.hasPassage(Cell{0, 0}, Cell{0, 1}));
}

TEST_CASE("MazeGenerator: seeds the strategy's Random from seed") {
    RecordingTree rec;
    MazeGenerator gen(rec);
    gen.generate(3, 3, 42);
    CHECK(rec.firstValue == 1608637542u);
    gen.generate(3, 3, 42);
    CHECK(rec.firstValue == 1608637542u);
}

TEST_CASE("MazeGenerator: degenerate fields") {
    SnakeTree snake;
    MazeGenerator gen(snake);
    CHECK(gen.generate(1, 1, 0).totalPassages() == 0);
    CHECK(gen.generate(1, 7, 0).isSpanningTree());
    CHECK(gen.generate(7, 1, 0).isSpanningTree());
    CHECK_THROWS_AS(gen.generate(0, 5, 0), std::invalid_argument);
}

TEST_CASE("MazeGenerator: rejects a strategy that breaks FT-02") {
    TooManyEdgesTree tooMany;
    CHECK_THROWS_AS(MazeGenerator(tooMany).generate(3, 3, 1), std::logic_error);

    CycleTree cycle;
    CHECK_THROWS_AS(MazeGenerator(cycle).generate(3, 2, 1), std::logic_error);

    DiagonalTree diagonal;
    CHECK_THROWS_AS(MazeGenerator(diagonal).generate(2, 2, 1), std::invalid_argument);
}

TEST_CASE("Maze::isSpanningTree") {
    Maze empty(2, 2);
    CHECK_FALSE(empty.isSpanningTree());  // 0 проходов из 3 нужных

    Maze single(1, 1);
    CHECK(single.isSpanningTree());  // одна клетка — уже дерево

    Maze ring(2, 2);  // 4 прохода — цикл
    ring.openPassage(Cell{0, 0}, Cell{1, 0});
    ring.openPassage(Cell{1, 0}, Cell{1, 1});
    ring.openPassage(Cell{1, 1}, Cell{0, 1});
    ring.openPassage(Cell{0, 1}, Cell{0, 0});
    CHECK_FALSE(ring.isSpanningTree());
}
