#pragma once

#include <string>
#include <vector>

#include "maze/spanning_tree.h"

namespace maze {

// Остов методом случайного поиска в глубину (recursive backtracker),
// но на явном стеке, без рекурсии: на поле 200 × 200 глубина доходит
// до 40 000 вызовов, и рекурсия переполнила бы стек вызовов.
//
// Обход начинается в клетке (0,0). Из текущей клетки идём в случайного
// непосещённого соседа и открываем проход; если таких нет — возвращаемся
// по стеку назад. Даёт длинные извилистые коридоры и мало тупиков.
class DfsTree : public ISpanningTree {
public:
    std::string name() const override { return "dfs"; }
    std::vector<Edge> selectEdges(const Maze& grid, Random& rng) const override;
};

}  // namespace maze
