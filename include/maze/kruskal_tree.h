#pragma once

#include "maze/spanning_tree.h"

namespace maze {

// Выбирает рёбра остова алгоритмом Краскала.
class KruskalTree : public ISpanningTree {
public:
    std::string name() const override;
    std::vector<Edge> selectEdges(const Maze& grid, Random& rng) const override;
};

}  // namespace maze
