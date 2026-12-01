#pragma once

#include <cstdint>
#include <vector>

#include "maze/types.h"

namespace maze {

// Прямоугольный лабиринт на сетке. Хранит только геометрию:
// какие проходы между соседними клетками открыты. Старт и финиш здесь не хранятся.
//
// У каждой клетки два флага: «правая стена» и «нижняя стена».
// Каждая стена между двумя клетками хранится ровно в одном месте,
// поэтому проход a–b всегда симметричен: hasPassage(a, b) == hasPassage(b, a).
// Внешние границы поля закрыты всегда.
class Maze {
public:
    // Создаёт поле width × height, все стены закрыты.
    // Бросает std::invalid_argument, если width < 1 или height < 1.
    Maze(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }
    int cellCount() const { return width_ * height_; }

    // Клетка лежит внутри поля.
    bool contains(Cell c) const;

    // Клетки a и b соседние по стороне (не по диагонали) и обе внутри поля.
    bool areAdjacent(Cell a, Cell b) const;

    // Открыть проход между соседними клетками.
    // Бросает std::invalid_argument, если клетки не соседние или вне поля.
    void openPassage(Cell a, Cell b);

    // Открыт ли проход между a и b. Для несоседних клеток — false.
    bool hasPassage(Cell a, Cell b) const;

    // Соседи, в которые из cell можно пройти (через открытый проход).
    // Порядок фиксирован: вверх, вправо, вниз, влево.
    std::vector<Cell> neighbors(Cell cell) const;

    // Соседи по сетке внутри поля, независимо от стен. Нужны генераторам.
    // Порядок тот же: вверх, вправо, вниз, влево.
    std::vector<Cell> gridNeighbors(Cell cell) const;

    // Число открытых проходов у клетки (0..4). Нужно метрике: тупик = 1, развилка = 3–4.
    int passageCount(Cell cell) const;

    // Общее число открытых проходов. У остовного дерева равно cellCount() - 1.
    int totalPassages() const;

    // ФТ-02: лабиринт связный (из любой клетки можно дойти до любой)
    // и без циклов. Вместе это остовное дерево, и тогда проходов ровно cellCount() - 1.
    // Проверка: проходов N - 1 и обход из (0,0) достигает всех N клеток.
    bool isSpanningTree() const;

    // Перевод клетки в линейный индекс y * width + x и обратно.
    int index(Cell c) const { return c.y * width_ + c.x; }
    Cell cellAt(int idx) const { return Cell{idx % width_, idx / width_}; }

private:
    enum : std::uint8_t { kRightWall = 1, kBottomWall = 2 };

    int width_;
    int height_;
    std::vector<std::uint8_t> walls_;  // флаги стен, по одному байту на клетку
};

}  // namespace maze
