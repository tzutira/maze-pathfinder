#include "maze/kruskal_tree.h"

#include <cstddef>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>

namespace maze {
namespace {

class DisjointSets {
public:
    explicit DisjointSets(int count) : parent_(count), size_(count, 1) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    bool unite(int a, int b) {
        int rootA = root(a);
        int rootB = root(b);
        if (rootA == rootB) {
            return false;
        }
        if (size_[rootA] < size_[rootB]) {
            std::swap(rootA, rootB);
        }
        parent_[rootB] = rootA;
        size_[rootA] += size_[rootB];
        return true;
    }

private:
    int root(int index) {
        while (parent_[index] != index) {
            parent_[index] = parent_[parent_[index]];
            index = parent_[index];
        }
        return index;
    }

    std::vector<int> parent_;
    std::vector<int> size_;
};

}  // namespace

std::string KruskalTree::name() const {
    return "kruskal";
}

std::vector<Edge> KruskalTree::selectEdges(const Maze& grid, Random& rng) const {
    const int count = grid.cellCount();
    const int treeSize = count - 1;
    const auto candidateCount = static_cast<std::size_t>(count - grid.height())
                              + static_cast<std::size_t>(count - grid.width());
    if (candidateCount > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        throw std::length_error("KruskalTree: too many grid edges");
    }

    std::vector<Edge> candidates;
    candidates.reserve(candidateCount);
    for (int index = 0; index < count; ++index) {
        const Cell cell = grid.cellAt(index);
        if (cell.x + 1 < grid.width()) {
            candidates.push_back({cell, {cell.x + 1, cell.y}});
        }
        if (cell.y + 1 < grid.height()) {
            candidates.push_back({cell, {cell.x, cell.y + 1}});
        }
    }
    rng.shuffle(candidates);

    DisjointSets components(count);
    std::vector<Edge> tree;
    tree.reserve(treeSize);
    for (const Edge& edge : candidates) {
        if (components.unite(grid.index(edge.a), grid.index(edge.b))) {
            tree.push_back(edge);
            if (static_cast<int>(tree.size()) == treeSize) {
                break;
            }
        }
    }
    return tree;
}

}  // namespace maze
