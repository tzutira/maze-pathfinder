# Генератор лабиринтов и поиск пути

Учебный командный проект №20 на C++ по дисциплине «Технологии индустриального программирования».
Консольное приложение строит случайный лабиринт (DFS или Краскал) и находит кратчайший путь (BFS или A*).

## Документы

- [Инструкция по GitHub и правила команды](CONTRIBUTING.md)
- Заготовка описания запроса на слияние: `.github/pull_request_template.md`

## Структура

```
CMakeLists.txt   # цели maze_core, maze, maze_tests; CTest
include/maze/    # интерфейсы: Maze, ISpanningTree, ISolver
src/             # модель, генераторы, решатели, метрики
app/             # разбор параметров, вывод карты
tests/           # тесты Т-01…Т-07, doctest в tests/third_party/
docs/            # спецификация и UML
```

## Сборка и тесты

Нужны CMake 3.15+ и компилятор C++17 (Visual Studio 2019/2022 или Build Tools).

```
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Программа после сборки: `build\Release\maze.exe` (Visual Studio) или `build/maze` (Ninja, Makefile).

## Пример запуска

Будет добавлен вместе с консольным приложением.
