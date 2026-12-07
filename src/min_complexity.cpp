#include "maze/min_complexity.h"

#include <sstream>
#include <stdexcept>
#include <utility>

namespace maze {

MinComplexityResult generateWithMinComplexity(const MazeGenerator& generator, int width, int height,
                                              std::uint32_t seed, double minComplexity,
                                              int maxAttempts) {
    // !(a >= 0 && a <= 1) отсекает и NaN.
    if (!(minComplexity >= 0.0 && minComplexity <= 1.0)) {
        throw std::invalid_argument("generateWithMinComplexity: threshold must be in [0, 1]");
    }
    if (maxAttempts < 1) {
        throw std::invalid_argument("generateWithMinComplexity: maxAttempts must be >= 1");
    }

    const Cell start{0, 0};
    double best = -1.0;
    std::uint32_t current = seed;
    for (int attempt = 1; attempt <= maxAttempts; ++attempt) {
        Maze maze = generator.generate(width, height, current);  // проверяет размер поля
        const Cell goal{maze.width() - 1, maze.height() - 1};
        const MazeMetrics metrics = analyze(maze, start, goal);
        if (metrics.complexity >= minComplexity) {
            return MinComplexityResult{std::move(maze), current, attempt, metrics};
        }
        if (metrics.complexity > best) {
            best = metrics.complexity;
        }
        ++current;  // переполнение uint32 определено: после 4294967295 идёт 0
    }

    std::ostringstream message;
    message << "complexity " << minComplexity << " not reached in " << maxAttempts
            << " attempts (best " << best << ", seeds " << seed << "..."
            << static_cast<std::uint32_t>(seed + static_cast<std::uint32_t>(maxAttempts - 1)) << ")";
    throw std::runtime_error(message.str());
}

}  // namespace maze
