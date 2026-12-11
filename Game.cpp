#include "Game.h"
#include "ConsoleColors.h"

#include <iostream>
#include <sstream>

using namespace std;

// читаем выбранный пункт меню, q — выход
bool Game::readMenuChoice(int& choice) {
    while (true) {
        cout << "Выберите пункт (или q для выхода): ";
        string line;

        if (!getline(cin, line)) {
            return false;
        }

        if (line == "q" || line == "Q") {
            return false;
        }

        stringstream input(line);
        char extra;

        if ((input >> choice) && !(input >> extra) && choice >= 1 && choice <= 5) {
            return true;
        }

        cout << Colors::RED << "Неверный ввод. Введите число от 1 до 5.\n" << Colors::RESET;
    }
}

// читаем число или команду игрока
Game::GameInputResult Game::readGameNumber(
    const string& message,
    int minValue,
    int maxValue,
    int& value,
    bool allowSave
) {
    while (true) {
        cout << message;
        string line;

        if (!getline(cin, line)) {
            return GameInputResult::ExitProgram;
        }

        if (line == "q" || line == "Q") {
            return GameInputResult::ExitProgram;
        }

        if (line == "0") {
            return GameInputResult::BackToMenu;
        }

        if (line == "s" || line == "S") {
            if (allowSave) {
                return GameInputResult::SaveGame;
            }

            cout << "Сохранить игру можно только перед началом хода.\n";
            continue;
        }

        stringstream input(line);
        char extra;

        if ((input >> value) && !(input >> extra) &&
            value >= minValue && value <= maxValue) {
            return GameInputResult::Number;
        }

        cout << Colors::RED << "Неверный ввод. Попробуйте ещё раз.\n" << Colors::RESET;
    }
}
