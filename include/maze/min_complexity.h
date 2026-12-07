#pragma once

#include <cstdint>

#include "maze/maze.h"
#include "maze/maze_generator.h"
#include "maze/metrics.h"

namespace maze {

// Предел числа попыток для ФТ-07 по умолчанию. При S_min = 0.15 на поле 20 × 20
// порог достигается с первой попытки (ФТ-06, замеры на 200 картах),
// так что 1000 — большой запас и при этом ограниченное время работы.
constexpr int kDefaultMaxAttempts = 1000;

// Итог генерации под порог сложности.
struct MinComplexityResult {
    Maze maze;            // первая карта с S >= порога
    std::uint32_t seed;   // seed этой карты: generate(width, height, seed) даёт ту же карту
    int attempts;         // сколько seed перебрано, включая удачный (1 — с первой попытки)
    MazeMetrics metrics;  // показатели ФТ-06 этой карты (старт и финиш — углы поля)
};

// ФТ-07: перебирает seed, seed + 1, seed + 2, … (по модулю 2^32), пока
// сложность S карты не станет >= minComplexity, но не больше maxAttempts раз.
// Старт — (0, 0), финиш — правый нижний угол, как в приложении.
//
// Бросает:
//  - std::invalid_argument, если minComplexity не в [0, 1] или maxAttempts < 1,
//    а также при неверном размере поля (как MazeGenerator::generate);
//  - std::runtime_error, если за maxAttempts попыток порог не достигнут.
//    Текст ошибки содержит порог, число попыток и лучший найденный S.
MinComplexityResult generateWithMinComplexity(const MazeGenerator& generator, int width, int height,
                                              std::uint32_t seed, double minComplexity,
                                              int maxAttempts = kDefaultMaxAttempts);

}  // namespace maze
