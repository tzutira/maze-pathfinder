# Генератор лабиринтов и поиск пути

[![CI](https://github.com/tzutira/maze-pathfinder/actions/workflows/ci.yml/badge.svg)](https://github.com/tzutira/maze-pathfinder/actions/workflows/ci.yml)

Учебный командный проект №20 на C++ по дисциплине «Технологии индустриального программирования».
Консольное приложение строит случайный лабиринт (DFS или Краскал) и находит кратчайший путь (BFS или A*).

## Установка

1. Скачать архив `maze-<версия>-win64.zip`: из раздела Artifacts последнего успешного запуска [CI](https://github.com/tzutira/maze-pathfinder/actions/workflows/ci.yml) или собрать самому (ниже).
2. Распаковать в любую папку. Visual C++ Redistributable и другие библиотеки не нужны.
3. В терминале в папке архива: `.\maze.exe --width 20 --height 10 --seed 42`.

Удаление — удалить папку. Подробно, включая проверку на чистой Windows: [раздел 4 спецификации](docs/srs/section-4-install.md).

## Документы

- [Спецификация требований (SRS), все разделы по порядку](docs/README.md)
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
.github/         # CI: сборка и тесты на Windows и Linux
```

## Сборка и тесты

Нужны CMake 3.15+ и компилятор C++17 (Visual Studio 2019/2022 или Build Tools).

```
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Программа после сборки: `build\Release\maze.exe` (Visual Studio) или `build/maze` (Ninja, Makefile).

Архив для передачи пользователю (`dist/maze-<версия>-win64.zip`):

```
cpack --config build/CPackConfig.cmake -C Release
```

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
dead_ends: 2
branches: 1
off_path: 0.333
complexity: 0.500
```

В Windows подставьте путь к maze.exe из раздела сборки. По умолчанию поле 10 × 8, генератор dfs, решатель bfs, seed выбирается автоматически. Для сравнения повторите команду с тем же seed и замените bfs на astar. Символ # обозначает стену, пробел — открытое пространство, * — маршрут, S и F — старт и финиш. На поле 1 × 1 символ S обозначает обе точки.

Для запуска алгоритма Краскала передайте `--generator kruskal`. Под картой выводятся число тупиков и развилок, доля клеток вне маршрута и показатель сложности. Параметр `--min-complexity` пока принимает только 0, при котором подходит любая карта. Подбор карты под положительный порог (ФТ-07) реализован в библиотеке, функция `generateWithMinComplexity()`.

- [Требования к консоли, сценарии и диаграммы](docs/srs/ft-05-cli.md)
- [Описания показателей сложности и замеры](docs/srs/ft-06-complexity.md)

## Демонстрация в терминале

```powershell
.\build\Release\maze.exe --demo --width 12 --height 8 --generator kruskal --solver astar --seed 42
```

В сборке Ninja исполняемый файл находится непосредственно в каталоге сборки. В режиме `--demo` стены показаны лёгкой штриховкой, а путь от S до F — непрерывной линией. В терминалах с поддержкой цвета маршрут выделяется бирюзовым. Для повтора карты используйте те же размеры, генератор и seed. Обычный запуск выводит карту в ASCII.
