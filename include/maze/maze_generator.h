#pragma once

#include <cstdint>

#include "maze/maze.h"
#include "maze/spanning_tree.h"

namespace maze {

// Генератор лабиринта: общий код для всех алгоритмов.
// Создаёт поле, заводит Random от seed, просит у стратегии рёбра остова,
// открывает проходы и проверяет, что получилось остовное дерево (ФТ-02).
//
// Стратегию не владеет, а только ссылается на неё (агрегация на диаграмме классов):
// стратегия должна жить дольше генератора.
class MazeGenerator {
public:
    explicit MazeGenerator(const ISpanningTree& tree) : tree_(tree) {}

    // Один и тот же (width, height, seed) и стратегия всегда дают одну и ту же карту.
    // Бросает std::invalid_argument при width < 1 или height < 1,
    // std::logic_error, если стратегия вернула не остовное дерево.
    Maze generate(int width, int height, std::uint32_t seed) const;

    const ISpanningTree& tree() const { return tree_; }

private:
    const ISpanningTree& tree_;
};

}  // namespace maze
