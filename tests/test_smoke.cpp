// Проверка каркаса: тесты собираются, видят maze_core и запускаются через ctest.
#include <string>

#include "doctest.h"
#include "maze/version.h"

TEST_CASE("каркас: библиотека maze_core подключается") {
    CHECK(std::string(maze::version()) == "0.1.0");
}
