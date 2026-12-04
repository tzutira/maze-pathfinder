#include "demo.h"

#include <cstdlib>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace {

// Windows Terminal принимает UTF-8 и ANSI при включённом режиме VT.
// При перенаправлении пишем обычный UTF-8 без управляющих последовательностей.
class DemoTerminal {
public:
    DemoTerminal() {
#ifdef _WIN32
        if (GetConsoleMode(output_, &mode_)) {
            codePage_ = GetConsoleOutputCP();
            SetConsoleOutputCP(CP_UTF8);
            color = SetConsoleMode(output_, mode_ | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
        }
#else
        color = isatty(STDOUT_FILENO) != 0;
#endif
        if (std::getenv("NO_COLOR")) color = false;
    }

    ~DemoTerminal() {
#ifdef _WIN32
        if (codePage_) {
            std::cout.flush();
            SetConsoleMode(output_, mode_);
            SetConsoleOutputCP(codePage_);
        }
#endif
    }

    bool color = false;

private:
#ifdef _WIN32
    HANDLE output_ = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode_ = 0;
    UINT codePage_ = 0;
#endif
};

bool onRoute(char symbol) {
    return symbol == '*' || symbol == 'S' || symbol == 'F';
}

const char* routeGlyph(bool left, bool right, bool up) {
    if (left && right) return u8"━";
    if (left) return up ? u8"┛" : u8"┓";
    if (right) return up ? u8"┗" : u8"┏";
    return u8"┃";
}

}  // namespace

void printDemoMap(const std::vector<std::string>& rows) {
    DemoTerminal terminal;
    for (std::size_t y = 0; y < rows.size(); ++y) {
        std::string line;
        char style = '\0';
        for (std::size_t x = 0; x < rows[y].size(); ++x) {
            const char symbol = rows[y][x];
            if (terminal.color && symbol != style) {
                switch (symbol) {
                case '#': line += "\x1b[0;90m"; break;
                case 'S': line += "\x1b[1;32m"; break;
                case 'F': line += "\x1b[1;33m"; break;
                case '*': line += "\x1b[1;36m"; break;
                default:  line += "\x1b[0m"; break;
                }
                style = symbol;
            }
            if (onRoute(symbol)) {
                // Маршрут лежит внутри внешней рамки из стен.
                const bool right = onRoute(rows[y][x + 1]);
                if (symbol == '*') {
                    line += routeGlyph(onRoute(rows[y][x - 1]), right, onRoute(rows[y - 1][x]));
                } else {
                    line += symbol;
                }
                line += right ? u8"━" : " ";
            } else {
                line += symbol == '#' ? u8"░░" : "  ";
            }
        }
        if (terminal.color) line += "\x1b[0m";
        std::cout << line << '\n';
    }
    if (rows.size() == 3 && rows.front().size() == 3)
        std::cout << "S = start and finish\n\n";
    else
        std::cout << u8"S  start     ━━  route     F  finish\n\n";
}
