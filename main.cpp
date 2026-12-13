#include "Game.h"

#include <clocale>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

// настраиваем консоль и запускаем игру
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // включаем цвета в консоли Windows
    HANDLE outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD consoleMode = 0;

    if (GetConsoleMode(outputHandle, &consoleMode)) {
        SetConsoleMode(
            outputHandle,
            consoleMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
        );
    }

    setlocale(LC_ALL, ".UTF8");
#else
    setlocale(LC_ALL, "");
#endif

    Game game;
    game.run();

    return 0;
}
