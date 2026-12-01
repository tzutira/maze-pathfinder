#pragma once

#include <string>
#include <vector>

#include "maze/maze.h"
#include "maze/random.h"
#include "maze/types.h"

namespace maze {

// Ребро остова: проход между двумя соседними клетками.
struct Edge {
    Cell a;
    Cell b;
};

// Стратегия построения остовного дерева на сетке.
// Реализации: DfsTree (Участник 1), KruskalTree (Участник 3).
//
// Стратегия только ВЫБИРАЕТ рёбра. Стены открывает MazeGenerator,
// он же проверяет, что результат действительно остовное дерево.
class ISpanningTree {
public:
    virtual ~ISpanningTree() = default;

    // Имя для вывода и сообщений: "dfs", "kruskal".
    virtual std::string name() const = 0;

    // grid — пустое поле нужного размера (все стены закрыты): из него
    //   берутся размеры, gridNeighbors(), index() и cellAt().
    // rng — единственный источник случайности. Другие генераторы не создавать.
    //
    // Должна вернуть ровно grid.cellCount() - 1 рёбер между соседними клетками,
    // без повторов, образующих дерево (связное и без циклов).
    virtual std::vector<Edge> selectEdges(const Maze& grid, Random& rng) const = 0;
};

}  // namespace maze
