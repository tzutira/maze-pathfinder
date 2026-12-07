// ФТ-07: генерация под минимальную сложность перебором seed (Участник 1).
#include "doctest.h"

#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>

#include "maze/dfs_tree.h"
#include "maze/kruskal_tree.h"
#include "maze/min_complexity.h"

using maze::Cell;
using maze::DfsTree;
using maze::KruskalTree;
using maze::Maze;
using maze::MazeGenerator;
using maze::generateWithMinComplexity;

namespace {

// Отпечаток карты: 'R' — открыт проход вправо, 'D' — вниз, '.' — стена.
std::string signature(const Maze& m) {
    std::string s;
    for (int i = 0; i < m.cellCount(); ++i) {
        const Cell c = m.cellAt(i);
        s += m.hasPassage(c, Cell{c.x + 1, c.y}) ? 'R' : '.';
        s += m.hasPassage(c, Cell{c.x, c.y + 1}) ? 'D' : '.';
    }
    return s;
}

double complexityOf(const MazeGenerator& gen, int w, int h, std::uint32_t seed) {
    const Maze m = gen.generate(w, h, seed);
    return maze::analyze(m, {0, 0}, {w - 1, h - 1}).complexity;
}

}  // namespace

TEST_CASE("FT-07: threshold 0 accepts the first seed") {
    DfsTree dfs;
    const MazeGenerator gen(dfs);
    const auto result = generateWithMinComplexity(gen, 20, 20, 42, 0.0);
    CHECK(result.seed == 42u);
    CHECK(result.attempts == 1);
    CHECK(signature(result.maze) == signature(gen.generate(20, 20, 42)));
}

TEST_CASE("FT-07: the chosen S_min = 0.15 is reached and the map is reproducible by seed") {
    DfsTree dfs;
    KruskalTree kruskal;
    const maze::ISpanningTree* trees[] = {&dfs, &kruskal};
    for (const auto* tree : trees) {
        const MazeGenerator gen(*tree);
        for (std::uint32_t seed = 0; seed < 20; ++seed) {
            CAPTURE(tree->name());
            CAPTURE(seed);
            const auto result = generateWithMinComplexity(gen, 20, 20, seed, 0.15);
            CHECK(result.metrics.complexity >= 0.15);
            // Повтор по напечатанному seed даёт ту же карту — и без порога, и с ним (НФТ-01).
            CHECK(signature(gen.generate(20, 20, result.seed)) == signature(result.maze));
            const auto again = generateWithMinComplexity(gen, 20, 20, result.seed, 0.15);
            CHECK(again.attempts == 1);
            CHECK(signature(again.maze) == signature(result.maze));
        }
    }
}

TEST_CASE("FT-07: seeds are tried in order and every skipped map is below the threshold") {
    DfsTree dfs;
    const MazeGenerator gen(dfs);
    const double threshold = 0.23;  // у DFS на 20 × 20 это редко: нужен перебор
    const auto result = generateWithMinComplexity(gen, 20, 20, 0, threshold);
    REQUIRE(result.attempts > 1);
    CHECK(result.seed == static_cast<std::uint32_t>(result.attempts - 1));
    CHECK(result.metrics.complexity >= threshold);
    CHECK(complexityOf(gen, 20, 20, result.seed) == doctest::Approx(result.metrics.complexity));
    for (std::uint32_t s = 0; s < result.seed; ++s) {
        CAPTURE(s);
        CHECK(complexityOf(gen, 20, 20, s) < threshold);
    }
}

TEST_CASE("FT-07: seed wraps around after 4294967295") {
    DfsTree dfs;
    const MazeGenerator gen(dfs);
    const std::uint32_t last = std::numeric_limits<std::uint32_t>::max();
    // У seed 4294967295 S = 0.2225, поэтому при пороге 0.225 перебор уходит через 0.
    REQUIRE(complexityOf(gen, 20, 20, last) < 0.225);
    const auto result = generateWithMinComplexity(gen, 20, 20, last, 0.225);
    CHECK(result.attempts > 1);
    CHECK(result.seed == static_cast<std::uint32_t>(last + static_cast<std::uint32_t>(result.attempts - 1)));
    CHECK(result.seed < last);
}

TEST_CASE("FT-07: unreachable threshold ends with an error after K attempts") {
    KruskalTree kruskal;
    const MazeGenerator gen(kruskal);
    try {
        generateWithMinComplexity(gen, 20, 20, 7, 0.99, 25);
        FAIL("expected std::runtime_error");
    } catch (const std::runtime_error& e) {
        const std::string text = e.what();
        CHECK(text.find("0.99") != std::string::npos);
        CHECK(text.find("25 attempts") != std::string::npos);
        CHECK(text.find("seeds 7...31") != std::string::npos);
    }

    // В поле в одну строку или столбец S всегда 0 (ФТ-06): любой положительный порог недостижим.
    DfsTree dfs;
    CHECK_THROWS_AS(generateWithMinComplexity(MazeGenerator(dfs), 1, 7, 0, 0.01, 5), std::runtime_error);
    CHECK_THROWS_AS(generateWithMinComplexity(MazeGenerator(dfs), 7, 1, 0, 0.01, 5), std::runtime_error);
}

TEST_CASE("FT-07: invalid arguments") {
    DfsTree dfs;
    const MazeGenerator gen(dfs);
    CHECK_THROWS_AS(generateWithMinComplexity(gen, 10, 10, 0, -0.1), std::invalid_argument);
    CHECK_THROWS_AS(generateWithMinComplexity(gen, 10, 10, 0, 1.5), std::invalid_argument);
    CHECK_THROWS_AS(generateWithMinComplexity(gen, 10, 10, 0, std::nan("")), std::invalid_argument);
    CHECK_THROWS_AS(generateWithMinComplexity(gen, 10, 10, 0, 0.1, 0), std::invalid_argument);
    CHECK_THROWS_AS(generateWithMinComplexity(gen, 0, 10, 0, 0.1), std::invalid_argument);
    CHECK_NOTHROW(generateWithMinComplexity(gen, 1, 1, 0, 0.0));
}
