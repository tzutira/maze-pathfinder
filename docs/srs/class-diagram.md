# Диаграмма классов

Закрывает замечание преподавателя №5. По сравнению с версией 1 два наследника `IGenerator` заменены одним классом `MazeGenerator` со стратегией `ISpanningTree`. Генератор и поиск пути расширяются через два интерфейса: новый алгоритм генерации реализует `ISpanningTree`, новый алгоритм поиска — `ISolver`, остальной код не меняется.

Диаграмма соответствует коду в `include/maze/`, `src/` и `app/`. Общие типы `Maze`, `Cell`, `Path`, `Edge` и `Random` используются почти всеми классами; чтобы не загромождать рисунок, эти зависимости не показаны.

```mermaid
classDiagram
    direction TB

    class App {
        <<module app/main.cpp>>
        -parse(argc, argv) Options
        -render(grid, path, demo) void
        +main(argc, argv) int
    }

    class MazeGenerator {
        -tree_ : const ISpanningTree&
        +MazeGenerator(tree)
        +generate(width, height, seed) Maze
        +tree() const ISpanningTree&
    }

    class ISpanningTree {
        <<interface>>
        +name() string
        +selectEdges(grid, rng) vector~Edge~
    }

    class DfsTree {
        +name() string
        +selectEdges(grid, rng) vector~Edge~
    }

    class KruskalTree {
        +name() string
        +selectEdges(grid, rng) vector~Edge~
    }

    class DisjointSets {
        -parent_ : vector~int~
        -size_ : vector~int~
        +unite(a, b) bool
        -root(index) int
    }

    class ISolver {
        <<interface>>
        +solve(maze, start, goal) Path
    }

    class BfsSolver {
        +solve(maze, start, goal) Path
    }

    class AStarSolver {
        +solve(maze, start, goal) Path
    }

    class MazeMetrics {
        <<struct>>
        +deadEnds : int
        +branches : int
        +length : int
        +offPathFraction : double
        +complexity : double
        +levelWidths : vector~int~
    }

    class Metrics {
        <<module metrics.h>>
        +analyze(maze, start, goal) MazeMetrics
    }

    class MinComplexity {
        <<module min_complexity.h>>
        +generateWithMinComplexity(generator, w, h, seed, sMin, K) MinComplexityResult
    }

    class Maze {
        -width_ : int
        -height_ : int
        -walls_ : vector~uint8_t~
        +Maze(width, height)
        +cellCount() int
        +openPassage(a, b) void
        +hasPassage(a, b) bool
        +neighbors(cell) vector~Cell~
        +gridNeighbors(cell) vector~Cell~
        +passageCount(cell) int
        +totalPassages() int
        +isSpanningTree() bool
        +index(cell) int
        +cellAt(index) Cell
    }

    class Random {
        -engine_ : std::mt19937
        +next() uint32_t
        +nextIndex(n) int
        +shuffle(items) void
    }

    App --> MazeGenerator : создаёт по --generator
    App --> ISolver : вызывает по --solver
    App ..> MinComplexity : «use»
    MazeGenerator o-- ISpanningTree : tree_
    ISpanningTree <|-- DfsTree
    ISpanningTree <|-- KruskalTree
    KruskalTree *-- DisjointSets
    ISolver <|-- BfsSolver
    ISolver <|-- AStarSolver
    Metrics ..> MazeMetrics : «create»
    MinComplexity ..> MazeGenerator : «use»
    MinComplexity ..> Metrics : «use»
    MazeGenerator ..> Maze : «create»
    MazeGenerator ..> Random : «create»
```

## Типы связей

| Связь | Тип | Почему именно этот тип |
| --- | --- | --- |
| DfsTree, KruskalTree → ISpanningTree | Наследование (реализация интерфейса) | Алгоритмы генерации взаимозаменяемы: генератор работает с любым через общий интерфейс |
| BfsSolver, AStarSolver → ISolver | Наследование (реализация интерфейса) | Приложение вызывает любой решатель одинаково, выбор задаёт параметр `--solver` |
| MazeGenerator ◇— ISpanningTree | Агрегация | Генератор хранит ссылку на стратегию, но не владеет ею: стратегия создаётся отдельно и живёт дольше генератора |
| KruskalTree ◆— DisjointSets | Композиция | Система непересекающихся множеств создаётся внутри алгоритма Краскала и уничтожается вместе с ним; вне его она не существует |
| App → MazeGenerator, App → ISolver | Ассоциация | Приложение по параметрам `--generator` и `--solver` выбирает стратегию и решатель и вызывает их |
| App ⇢ MinComplexity ⇢ Metrics; MazeGenerator ⇢ Maze, Random | Зависимость | Класс вызывает или создаёт другой на время операции, но не хранит его |

## Структура кода по файлам

| Класс или модуль | Заголовок | Реализация |
| --- | --- | --- |
| `Maze`, `Cell`, `Path` | `include/maze/maze.h`, `include/maze/types.h` | `src/maze.cpp` |
| `Random` | `include/maze/random.h` | (в заголовке) |
| `ISpanningTree`, `Edge` | `include/maze/spanning_tree.h` | — |
| `MazeGenerator` | `include/maze/maze_generator.h` | `src/maze_generator.cpp` |
| `DfsTree` | `include/maze/dfs_tree.h` | `src/dfs_tree.cpp` |
| `KruskalTree`, `DisjointSets` | `include/maze/kruskal_tree.h` | `src/kruskal_tree.cpp` |
| `ISolver`, `BfsSolver`, `AStarSolver` | `include/maze/solver.h`, `bfs_solver.h`, `astar_solver.h` | `src/bfs_solver.cpp`, `src/astar_solver.cpp` |
| `MazeMetrics`, `analyze()` | `include/maze/metrics.h` | `src/metrics.cpp` |
| `generateWithMinComplexity()` | `include/maze/min_complexity.h` | `src/min_complexity.cpp` |
| Приложение | `app/demo.h` | `app/main.cpp`, `app/demo.cpp` |
