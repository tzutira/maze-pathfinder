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

```sh
./build/maze --width 3 --height 2 --generator dfs --solver bfs --seed 42
```

```
#######
#S**# #
###*# #
#  **F#
#######
seed: 42
length: 3
generator: dfs
solver: bfs
```

В Windows подставьте путь к maze.exe из раздела сборки. По умолчанию поле 10 × 8, генератор dfs, решатель bfs, seed выбирается автоматически. Для сравнения повторите команду с тем же seed и замените bfs на astar. Символ # обозначает стену, пробел — открытое пространство, * — маршрут, S и F — старт и финиш. На поле 1 × 1 символ S обозначает обе точки.

В этой сборке доступен DFS. Для kruskal и положительного --min-complexity программа сообщает об отсутствии соответствующего модуля. Порог 0 допускает любую карту. Вывод метрик ожидает подключения модуля участника 3.

[Требования к консоли, сценарии и диаграммы](docs/srs/ft-05-cli.md)
