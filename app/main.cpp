#include <charconv>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>

#include "maze/astar_solver.h"
#include "maze/bfs_solver.h"
#include "maze/dfs_tree.h"
#include "maze/kruskal_tree.h"
#include "maze/maze_generator.h"
#include "maze/metrics.h"
#include "maze/version.h"
#include "demo.h"

namespace {
struct Options {
    int width = 10;
    int height = 8;
    bool demo = false;
    std::string generator = "dfs";
    std::string solver = "bfs";
    std::optional<std::uint32_t> seed;
};

template<class T>
T integer(const std::string& value, const std::string& key) {
    T result{};
    const char* end = value.data() + value.size();
    auto parsed = std::from_chars(value.data(), end, result);
    if (parsed.ec != std::errc{} || parsed.ptr != end)
        throw std::invalid_argument(key + ": expected an integer in range");
    return result;
}

Options parse(int argc, char** argv) {
    Options options;
    std::set<std::string> seen;
    for (int i = 1; i < argc; ++i) {
        std::string key = argv[i];
        if (!seen.insert(key).second) throw std::invalid_argument(key + ": repeated option");
        if (key == "--demo") {
            options.demo = true;
            continue;
        }
        if (i + 1 == argc || std::string(argv[i + 1]).rfind("--", 0) == 0)
            throw std::invalid_argument(key + ": missing value");
        std::string value = argv[++i];
        if (key == "--width" || key == "--height") {
            int size = integer<int>(value, key);
            if (size < 1) throw std::invalid_argument(key + ": must be positive");
            (key == "--width" ? options.width : options.height) = size;
        } else if (key == "--seed") options.seed = integer<std::uint32_t>(value, key);
        else if (key == "--solver") {
            if (value != "bfs" && value != "astar") throw std::invalid_argument(key + ": expected bfs or astar");
            options.solver = value;
        } else if (key == "--generator") {
            if (value != "dfs" && value != "kruskal") throw std::invalid_argument(key + ": expected dfs or kruskal");
            options.generator = value;
        } else if (key == "--min-complexity") {
            std::istringstream input(value);
            double threshold;
            if (!(input >> std::noskipws >> threshold) || !input.eof() || !std::isfinite(threshold)
                || threshold < 0 || threshold > 1)
                throw std::invalid_argument(key + ": expected a number in [0,1]");
            if (threshold > 0) throw std::invalid_argument(key + ": threshold generation unavailable in this build");
        } else throw std::invalid_argument(key + ": unknown option");
    }
    if (options.width > std::numeric_limits<int>::max() / options.height)
        throw std::invalid_argument("--width/--height: too many cells");
    return options;
}

void render(const maze::Maze& grid, const maze::Path& path, bool demo) {
    const auto columns = 2 * static_cast<std::size_t>(grid.width()) + 1;
    std::vector<std::string> rows(2 * static_cast<std::size_t>(grid.height()) + 1, std::string(columns, '#'));
    for (int i = 0; i < grid.cellCount(); ++i) {
        auto cell = grid.cellAt(i);
        const auto x = 2ULL * cell.x + 1;
        const auto y = 2ULL * cell.y + 1;
        rows[y][x] = ' ';
        if (grid.hasPassage(cell, {cell.x + 1, cell.y})) rows[y][x + 1] = ' ';
        if (grid.hasPassage(cell, {cell.x, cell.y + 1})) rows[y + 1][x] = ' ';
    }
    auto previous = path.front();
    for (auto cell : path) {
        rows[2ULL * cell.y + 1][2ULL * cell.x + 1] = '*';
        rows[1ULL + previous.y + cell.y][1ULL + previous.x + cell.x] = '*';
        previous = cell;
    }
    rows[2ULL * previous.y + 1][2ULL * previous.x + 1] = 'F';
    rows[1][1] = 'S';
    if (demo) {
        printDemoMap(rows);
    } else {
        for (const auto& row : rows) std::cout << row << '\n';
    }
}
}

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string(argv[1]) == "--version") {
            std::cout << "maze " << maze::version() << '\n';
            return 0;
        }
        if (argc == 2 && std::string(argv[1]) == "--help") {
            std::cout << "maze [--width W] [--height H] [--generator dfs|kruskal] [--solver bfs|astar] "
                         "[--seed UINT32] [--min-complexity 0] [--demo]\n";
            return 0;
        }
        auto options = parse(argc, argv);
        const auto seed = options.seed ? *options.seed : std::random_device{}();
        maze::DfsTree dfs;
        maze::KruskalTree kruskal;
        const maze::ISpanningTree& tree =
            options.generator == "dfs" ? static_cast<const maze::ISpanningTree&>(dfs) : kruskal;
        auto grid = maze::MazeGenerator(tree).generate(options.width, options.height, seed);
        maze::BfsSolver bfs;
        maze::AStarSolver astar;
        const maze::ISolver& solver = options.solver == "bfs" ? static_cast<const maze::ISolver&>(bfs) : astar;
        const maze::Cell start{0, 0};
        const maze::Cell goal{grid.width() - 1, grid.height() - 1};
        auto path = solver.solve(grid, start, goal);
        if (path.empty()) throw std::logic_error("Generated maze has no solution");
        const auto metrics = maze::analyze(grid, start, goal);
        render(grid, path, options.demo);
        std::cout << "seed: " << seed << "\nlength: " << metrics.length
                  << "\ngenerator: " << options.generator << "\nsolver: " << options.solver
                  << "\ndead_ends: " << metrics.deadEnds << "\nbranches: " << metrics.branches
                  << std::fixed << std::setprecision(3)
                  << "\noff_path: " << metrics.offPathFraction
                  << "\ncomplexity: " << metrics.complexity << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
