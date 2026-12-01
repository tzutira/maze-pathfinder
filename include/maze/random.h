#pragma once

#include <cstdint>
#include <random>
#include <utility>
#include <vector>

namespace maze {

// Генератор случайных чисел от seed.
//
// Используется ТОЛЬКО сырой выход std::mt19937: его последовательность для данного
// seed закреплена стандартом C++ и одинакова в GCC, Clang и MSVC.
// std::uniform_int_distribution и std::shuffle сюда не пускаем: их алгоритм
// стандартом не зафиксирован, и одна и та же карта по seed разошлась бы между сборками (НФТ-01).
class Random {
public:
    explicit Random(std::uint32_t seed) : engine_(seed) {}

    // Следующее сырое 32-битное число.
    std::uint32_t next() { return static_cast<std::uint32_t>(engine_()); }

    // Равномерный индекс в [0, n). n должно быть >= 1.
    // Отбрасывание «хвоста» убирает перекос остатка от деления.
    int nextIndex(int n) {
        const std::uint64_t range = static_cast<std::uint64_t>(n);
        const std::uint64_t total = std::uint64_t{1} << 32;
        const std::uint64_t limit = total - total % range;
        std::uint64_t value = next();
        while (value >= limit) {
            value = next();
        }
        return static_cast<int>(value % range);
    }

    // Перемешивание Фишера–Йетса на nextIndex. Нужно Краскалу для порядка рёбер.
    template <typename T>
    void shuffle(std::vector<T>& items) {
        for (int i = static_cast<int>(items.size()) - 1; i > 0; --i) {
            const int j = nextIndex(i + 1);
            std::swap(items[static_cast<std::size_t>(i)], items[static_cast<std::size_t>(j)]);
        }
    }

private:
    std::mt19937 engine_;
};

}  // namespace maze
