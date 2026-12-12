# Корневой файл сборки проекта «Генератор лабиринтов и поиск пути».
#
# Три цели:
#   maze_core  — статическая библиотека: модель лабиринта, генераторы, решатели, метрики
#   maze       — консольное приложение (app/), использует maze_core
#   maze_tests — автоматические тесты на doctest, запускаются через ctest
#
# Сборка (из корня репозитория):
#   cmake -S . -B build
#   cmake --build build --config Release
#   ctest --test-dir build -C Release --output-on-failure

# 3.15 нужна для CMAKE_MSVC_RUNTIME_LIBRARY (статическая среда выполнения MSVC).
cmake_minimum_required(VERSION 3.15)

# Статическая среда выполнения MSVC (/MT): программе не нужен
# Visual C++ Redistributable на машине пользователя.
# Должно стоять ДО project(). На других компиляторах ни на что не влияет.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project(MazeGenerator
    VERSION 0.1.0
    DESCRIPTION "Генератор лабиринтов и поиск пути"
    LANGUAGES CXX)

# C++17: нужен для std::from_chars в разборе параметров.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Если тип сборки не задан (Makefile/Ninja), собираем Release.
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Предупреждения компилятора для наших целей.
if(MSVC)
    set(MAZE_WARNINGS /W4 /utf-8)
else()
    set(MAZE_WARNINGS -Wall -Wextra -Wpedantic)
endif()

# ---------------------------------------------------------------------------
# maze_core — библиотека
# Новый .cpp добавлять сюда, по одному файлу в строке (так меньше конфликтов
# при слиянии веток).
# ---------------------------------------------------------------------------
add_library(maze_core STATIC
    src/version.cpp
    # Участник 1
    src/maze.cpp
    src/maze_generator.cpp
    src/dfs_tree.cpp
    src/min_complexity.cpp
    # Участник 2 — поиск кратчайшего пути (BFS и A*)
    src/bfs_solver.cpp
    src/astar_solver.cpp
    # Участник 3 — Краскал и ФТ-06
    src/kruskal_tree.cpp
    src/metrics.cpp
)
target_include_directories(maze_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(maze_core PRIVATE ${MAZE_WARNINGS})

# ---------------------------------------------------------------------------
# maze — консольное приложение
# ---------------------------------------------------------------------------
add_executable(maze
    app/main.cpp
    app/demo.cpp
)
target_link_libraries(maze PRIVATE maze_core)
if(MINGW)
    target_link_options(maze PRIVATE -static)
endif()
target_compile_options(maze PRIVATE ${MAZE_WARNINGS})

# ---------------------------------------------------------------------------
# maze_tests — тесты (doctest одним заголовком, сеть при сборке не нужна)
# ---------------------------------------------------------------------------
enable_testing()

add_executable(maze_tests
    tests/test_main.cpp
    tests/test_smoke.cpp
    # Участник 1
    tests/test_maze.cpp
    tests/test_generator.cpp
    tests/test_dfs.cpp
    tests/test_min_complexity.cpp
    # Участник 2 — тесты решателей BFS и A*
    tests/test_solvers.cpp
    # Участник 3 — тесты Краскала и метрик
    tests/test_kruskal.cpp
    tests/test_metrics.cpp
)
target_link_libraries(maze_tests PRIVATE maze_core)
# SYSTEM: предупреждения внутри doctest.h не показываем.
target_include_directories(maze_tests SYSTEM PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests/third_party)
target_compile_options(maze_tests PRIVATE ${MAZE_WARNINGS})

add_test(NAME maze_tests COMMAND maze_tests)

# ---------------------------------------------------------------------------
# Установка и архив dist
#   cmake --install build --config Release --prefix <папка>   — программа в папку
#   cpack --config build/CPackConfig.cmake -C Release          — dist/maze-<версия>-<платформа>.zip
# В архиве программа, инструкция и спецификация. Среда MSVC статическая (/MT, см. выше),
# поэтому на чистой Windows не нужен Visual C++ Redistributable.
# ---------------------------------------------------------------------------
install(TARGETS maze RUNTIME DESTINATION .)
install(FILES README.md CONTRIBUTING.md DESTINATION .)
install(DIRECTORY docs DESTINATION .)
if(WIN32)
    install(FILES app/demo.cmd DESTINATION .)
endif()

if(WIN32)
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(MAZE_PLATFORM win64)
    else()
        set(MAZE_PLATFORM win32)
    endif()
else()
    string(TOLOWER "${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}" MAZE_PLATFORM)
endif()

set(CPACK_GENERATOR ZIP)
set(CPACK_PACKAGE_NAME maze)
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
set(CPACK_PACKAGE_FILE_NAME "maze-${PROJECT_VERSION}-${MAZE_PLATFORM}")
set(CPACK_PACKAGE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/dist")
set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY ON)
include(CPack)

# Участник 2 — интеграционные проверки консольного приложения
foreach(case IN ITEMS replay invalid metrics demo threshold)
    add_test(NAME cli_${case} COMMAND "${CMAKE_COMMAND}"
        "-DMAZE=$<TARGET_FILE:maze>" "-DCASE=${case}" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_cli.cmake")
endforeach()
