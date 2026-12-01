#include "maze/maze.h"

#include <cstdlib>
#include <stdexcept>
#include <string>

namespace maze {

Maze::Maze(int width, int height) : width_(width), height_(height) {
    if (width < 1 || height < 1) {
        throw std::invalid_argument("Maze: width and height must be >= 1, got " +
                                    std::to_string(width) + "x" + std::to_string(height));
    }
    // Все стены закрыты: у каждой клетки подняты оба флага.
    walls_.assign(static_cast<std::size_t>(width) * static_cast<std::size_t>(height),
                  kRightWall | kBottomWall);
}

bool Maze::contains(Cell c) const {
    return c.x >= 0 && c.x < width_ && c.y >= 0 && c.y < height_;
}

bool Maze::areAdjacent(Cell a, Cell b) const {
    if (!contains(a) || !contains(b)) {
        return false;
    }
    const int dx = std::abs(a.x - b.x);
    const int dy = std::abs(a.y - b.y);
    return dx + dy == 1;
}

void Maze::openPassage(Cell a, Cell b) {
    if (!areAdjacent(a, b)) {
        throw std::invalid_argument("Maze::openPassage: cells (" + std::to_string(a.x) + "," +
                                    std::to_string(a.y) + ") and (" + std::to_string(b.x) + "," +
                                    std::to_string(b.y) + ") are not adjacent inside the field");
    }
    // Стена между a и b хранится у верхней или левой из двух клеток.
    if (a.y == b.y) {
        const Cell left = (a.x < b.x) ? a : b;
        walls_[index(left)] &= static_cast<std::uint8_t>(~kRightWall);
    } else {
        const Cell top = (a.y < b.y) ? a : b;
        walls_[index(top)] &= static_cast<std::uint8_t>(~kBottomWall);
    }
}

bool Maze::hasPassage(Cell a, Cell b) const {
    if (!areAdjacent(a, b)) {
        return false;
    }
    if (a.y == b.y) {
        const Cell left = (a.x < b.x) ? a : b;
        return (walls_[index(left)] & kRightWall) == 0;
    }
    const Cell top = (a.y < b.y) ? a : b;
    return (walls_[index(top)] & kBottomWall) == 0;
}

std::vector<Cell> Maze::gridNeighbors(Cell cell) const {
    std::vector<Cell> result;
    if (!contains(cell)) {
        return result;
    }
    result.reserve(4);
    // Порядок фиксирован: вверх, вправо, вниз, влево.
    const Cell candidates[4] = {
        {cell.x, cell.y - 1},
        {cell.x + 1, cell.y},
        {cell.x, cell.y + 1},
        {cell.x - 1, cell.y},
    };
    for (const Cell& c : candidates) {
        if (contains(c)) {
            result.push_back(c);
        }
    }
    return result;
}

std::vector<Cell> Maze::neighbors(Cell cell) const {
    std::vector<Cell> result;
    for (const Cell& c : gridNeighbors(cell)) {
        if (hasPassage(cell, c)) {
            result.push_back(c);
        }
    }
    return result;
}

int Maze::passageCount(Cell cell) const {
    return static_cast<int>(neighbors(cell).size());
}

int Maze::totalPassages() const {
    int count = 0;
    for (int idx = 0; idx < cellCount(); ++idx) {
        const Cell c = cellAt(idx);
        // Каждый проход считаем один раз: только вправо и вниз.
        if (hasPassage(c, Cell{c.x + 1, c.y})) {
            ++count;
        }
        if (hasPassage(c, Cell{c.x, c.y + 1})) {
            ++count;
        }
    }
    return count;
}

bool Maze::isSpanningTree() const {
    // Граф с N вершинами и N - 1 рёбрами — дерево тогда и только тогда, когда он связный.
    if (totalPassages() != cellCount() - 1) {
        return false;
    }
    // Обход на явном стеке: на больших полях рекурсия переполнила бы стек вызовов.
    std::vector<char> visited(static_cast<std::size_t>(cellCount()), 0);
    std::vector<Cell> stack{Cell{0, 0}};
    visited[0] = 1;
    int reached = 1;
    while (!stack.empty()) {
        const Cell current = stack.back();
        stack.pop_back();
        for (const Cell& next : neighbors(current)) {
            const auto idx = static_cast<std::size_t>(index(next));
            if (!visited[idx]) {
                visited[idx] = 1;
                ++reached;
                stack.push_back(next);
            }
        }
    }
    return reached == cellCount();
}

}  // namespace maze
