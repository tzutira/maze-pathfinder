#include "doctest.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

#include "maze/dfs_tree.h"
#include "maze/kruskal_tree.h"
#include "maze/maze_generator.h"
#include "maze/metrics.h"

using maze::Maze;
using maze::Path;
using maze::analyze;

namespace {

// Порог для серии замеров 20 × 20 из ФТ-06.
constexpr double measuredThreshold = 0.15;

}  // namespace

TEST_CASE("T-07 metrics: a snake has zero complexity") {
    Maze grid(3, 3);
    const Path corridor{{0, 0}, {1, 0}, {2, 0}, {2, 1}, {1, 1},
                        {0, 1}, {0, 2}, {1, 2}, {2, 2}};
    for (std::size_t i = 1; i < corridor.size(); ++i) {
        grid.openPassage(corridor[i - 1], corridor[i]);
    }
    REQUIRE(grid.isSpanningTree());

    const auto metrics = analyze(grid, {0, 0}, {2, 2});
    CHECK(metrics.deadEnds == 0);
    CHECK(metrics.branches == 0);
    CHECK(metrics.length == 8);
    CHECK(metrics.offPathFraction == 0);
    CHECK(metrics.complexity == 0);
    CHECK(metrics.complexity < measuredThreshold);
    CHECK(metrics.levelWidths == std::vector<int>(9, 1));
}

TEST_CASE("T-07 metrics: a hand-built tree has two branches and two counted dead ends") {
    Maze grid(3, 3);
    grid.openPassage({0, 0}, {0, 1});
    grid.openPassage({0, 1}, {0, 2});
    grid.openPassage({0, 2}, {1, 2});
    grid.openPassage({1, 2}, {2, 2});
    grid.openPassage({0, 1}, {1, 1});
    grid.openPassage({1, 1}, {2, 1});
    grid.openPassage({1, 1}, {1, 0});
    grid.openPassage({1, 0}, {2, 0});
    REQUIRE(grid.isSpanningTree());

    const auto metrics = analyze(grid, {0, 0}, {2, 2});
    CHECK(metrics.deadEnds == 2);
    CHECK(metrics.branches == 2);
    CHECK(metrics.length == 4);
    CHECK(metrics.offPathFraction == doctest::Approx(4.0 / 9));
    CHECK(metrics.complexity == doctest::Approx(4.0 / 9));
    const std::vector<int> widths{1, 1, 2, 3, 2};
    CHECK(metrics.levelWidths == widths);

    // Старт и финиш могут быть внутренними клетками, а развилки считаются и в них.
    const auto fromBranches = analyze(grid, {0, 1}, {1, 1});
    CHECK(fromBranches.deadEnds == 4);
    CHECK(fromBranches.branches == 2);
    CHECK(fromBranches.length == 1);
    CHECK(fromBranches.offPathFraction == doctest::Approx(7.0 / 9));
    CHECK(fromBranches.complexity == doctest::Approx(6.0 / 9));
}

TEST_CASE("T-07 metrics: a single cell") {
    const auto metrics = analyze(Maze(1, 1), {0, 0}, {0, 0});
    CHECK(metrics.deadEnds == 0);
    CHECK(metrics.branches == 0);
    CHECK(metrics.length == 0);
    CHECK(metrics.offPathFraction == 0);
    CHECK(metrics.complexity == 0);
    CHECK(metrics.levelWidths == std::vector<int>{1});
}

TEST_CASE("Metrics reject endpoints outside the grid or without a connecting path") {
    const Maze grid(2, 1);
    CHECK_THROWS_AS(analyze(grid, {-1, 0}, {0, 0}), std::invalid_argument);
    CHECK_THROWS_AS(analyze(grid, {0, 0}, {2, 0}), std::invalid_argument);
    CHECK_THROWS_AS(analyze(grid, {0, 0}, {1, 0}), std::invalid_argument);
}

TEST_CASE("T-07 generated: both generators meet the measured complexity threshold") {
    constexpr int side = 20;
    constexpr int cellCount = side * side;
    constexpr std::uint32_t seedCount = 100;
    const maze::DfsTree dfs;
    const maze::KruskalTree kruskal;
    const maze::ISpanningTree* generators[] = {&dfs, &kruskal};

    for (const auto* tree : generators) {
        const auto name = tree->name();
        const maze::MazeGenerator generator(*tree);
        int deadEnds = 0;
        int branches = 0;
        int length = 0;
        double minComplexity = 1;
        double maxComplexity = 0;
        for (std::uint32_t seed = 0; seed < seedCount; ++seed) {
            CAPTURE(name);
            CAPTURE(seed);
            const auto grid = generator.generate(side, side, seed);
            const auto metrics = analyze(grid, {0, 0}, {side - 1, side - 1});
            CHECK(metrics.complexity >= measuredThreshold);
            deadEnds += metrics.deadEnds;
            branches += metrics.branches;
            length += metrics.length;
            minComplexity = std::min(minComplexity, metrics.complexity);
            maxComplexity = std::max(maxComplexity, metrics.complexity);
        }
        const double runs = seedCount;
        MESSAGE(name, " (", seedCount, " seeds): D=", deadEnds / runs,
                ", B=", branches / runs, ", L=", length / runs,
                ", P=", (cellCount - 1 - length / runs) / cellCount,
                ", S=", (deadEnds + branches) / (runs * cellCount),
                ", S range=[", minComplexity, ", ", maxComplexity, "]");
    }
}
