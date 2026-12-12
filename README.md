# Генератор лабиринтов и поиск пути

[![CI](https://github.com/tzutira/maze-pathfinder/actions/workflows/ci.yml/badge.svg)](https://github.com/tzutira/maze-pathfinder/actions/workflows/ci.yml)

Учебный командный проект №20 на C++ по дисциплине «Технологии индустриального программирования».
Консольное приложение строит случайный лабиринт (DFS или Краскал) и находит кратчайший путь (BFS или A*).

## Быстрый запуск на Windows 10/11 x64

1. Скачайте **maze-0.1.0-win64.zip** из [Releases](https://github.com/tzutira/maze-pathfinder/releases), если выпуск опубликован, или возьмите архив у команды. Для участников GitHub архив также доступен в [Actions](https://github.com/tzutira/maze-pathfinder/actions/workflows/ci.yml) — выберите успешный запуск для main и скачайте артефакт **maze-win64**. Внутри артефакта лежит ZIP программы.
2. Распакуйте архив целиком. В папке рядом с `maze.exe` откройте **demo.cmd** двойным щелчком. Окно останется открытым до нажатия клавиши. Интернет и Visual Studio для запуска не нужны.
3. Для своего примера откройте PowerShell в этой же папке. Команды ниже показывают одну карту с двумя решателями, затем подбор карты по сложности.

```powershell
.\maze.exe --demo --width 12 --height 8 --generator kruskal --solver astar --seed 42
.\maze.exe --demo --width 12 --height 8 --generator kruskal --solver bfs --seed 42
.\maze.exe --width 20 --height 20 --generator dfs --seed 0 --min-complexity 0.225
```

В первых двух запусках путь содержит 20 шагов. В третьем программа выберет seed 5. Повторите третий запуск с `--seed 5` без порога, чтобы получить ту же карту. Все параметры показаны в `.\maze.exe --help`.

**Как читать результат.** Маршрут идёт от S до F. `dead_ends` и `branches` показывают число тупиков и развилок, `off_path` — долю клеток вне пути. Сложность `complexity` равна сумме тупиков и развилок, делённой на число клеток. На 100 картах 20 × 20 у каждого генератора средняя сложность составила 0,202 у DFS и 0,562 у Краскала.

Если скачан **Code → Download ZIP**, это исходный код. Перейдите к [сборке и тестам](#сборка-и-тесты).

## Документы

- [Спецификация в PDF](docs/maze-specification.pdf)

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

Нужны CMake 3.20+ и компилятор C++17 (Visual Studio 2019/2022 или Build Tools).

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

Для запуска алгоритма Краскала передайте `--generator kruskal`. Под картой выводятся число тупиков и развилок, доля клеток вне маршрута и показатель сложности. Параметр `--min-complexity` принимает число от 0 до 1 с десятичной точкой. Программа проверяет до 1000 последовательных seed и сообщает об ошибке, если порог недостижим за это число попыток.

- [Требования к консоли, сценарии и диаграммы](docs/srs/ft-05-cli.md)
- [Описания показателей сложности и замеры](docs/srs/ft-06-complexity.md)

## Демонстрация в терминале

```powershell
.\build\Release\maze.exe --demo --width 12 --height 8 --generator kruskal --solver astar --seed 42
```

В сборке Ninja исполняемый файл находится непосредственно в каталоге сборки. В режиме `--demo` стены показаны лёгкой штриховкой, а путь от S до F — непрерывной линией. В терминалах с поддержкой цвета маршрут выделяется бирюзовым. Для повтора карты используйте те же размеры, генератор и seed. Обычный запуск выводит карту в ASCII.
