#pragma once

#include <vector>

namespace maze {

// Клетка поля: x — столбец (0..width-1), y — строка (0..height-1).
// Общий тип для всех модулей. Менять только по согласованию с Участником 2.
struct Cell {
    int x = 0;
    int y = 0;

    friend bool operator==(const Cell& a, const Cell& b) { return a.x == b.x && a.y == b.y; }
    friend bool operator!=(const Cell& a, const Cell& b) { return !(a == b); }
};

// Маршрут: последовательность соседних клеток от старта до финиша включительно.
// Пустой путь означает, что финиш недостижим.
using Path = std::vector<Cell>;

}  // namespace maze
