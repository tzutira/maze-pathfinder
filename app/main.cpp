// Консольное приложение. Пока только проверяет, что сборка и связь с maze_core работают.
// Разбор параметров и вывод карты пишет Участник 2.

#include <iostream>

#include "maze/version.h"

int main() {
    std::cout << "maze " << maze::version() << "\n";
    return 0;
}
