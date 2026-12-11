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

// вводим имена игроков, q — выход
bool Game::choosePlayers() {
    string firstName;
    string secondName;

    cout << "Имя первого игрока (X): ";
    if (!getline(cin, firstName)) {
        return false;
    }
    if (firstName == "q" || firstName == "Q") {
        return false;
    }

    while (firstName.empty()) {
        cout << "Имя не должно быть пустым. Введите имя первого игрока: ";
        if (!getline(cin, firstName)) {
            return false;
        }
        if (firstName == "q" || firstName == "Q") {
            return false;
        }
    }

    cout << "Имя второго игрока (O): ";
    if (!getline(cin, secondName)) {
        return false;
    }
    if (secondName == "q" || secondName == "Q") {
        return false;
    }

    while (secondName.empty()) {
        cout << "Имя не должно быть пустым. Введите имя второго игрока: ";
        if (!getline(cin, secondName)) {
            return false;
        }
        if (secondName == "q" || secondName == "Q") {
            return false;
        }
    }

    first.name = firstName;
    first.symbol = 'X';
    second.name = secondName;
    second.symbol = 'O';

    board.reset();
    currentPlayer = 0;
    moves = 0;
    gameReady = true;

    cout << Colors::GREEN << "Игроки сохранены. Теперь можно начать игру.\n" << Colors::RESET;
    return true;
}

// ставим фишку и поворачиваем квадрант
Game::MoveResult Game::makeMove() {
    Player& player = (currentPlayer == 0) ? first : second;
    int row;
    int col;
    int quadrant;
    int direction;

    cout << "\n" << player.name << ", ваш ход (" << player.symbol << ").\n";
    cout << "Команды: 0 — в меню, q — выход, s — сохранить игру.\n";

    GameInputResult result = readGameNumber(
        "Строка (1-6): ", 1, 6, row, true
    );

    if (result == GameInputResult::BackToMenu) {
        return MoveResult::BackToMenu;
    }
    if (result == GameInputResult::ExitProgram) {
        return MoveResult::ExitProgram;
    }
    if (result == GameInputResult::SaveGame) {
        if (saveGame()) {
            return MoveResult::Saved;
        }
        return MoveResult::Retry;
    }

    result = readGameNumber("Столбец (1-6): ", 1, 6, col, false);

    if (result == GameInputResult::BackToMenu) {
        return MoveResult::BackToMenu;
    }
    if (result == GameInputResult::ExitProgram) {
        return MoveResult::ExitProgram;
    }

    row--;
    col--;

    if (!board.put(row, col, player.symbol)) {
        cout << Colors::RED << "Эта клетка уже занята. Выберите другую.\n" << Colors::RESET;
        return MoveResult::Retry;
    }

    board.print();

    result = readGameNumber("Квадрант (1-4): ", 1, 4, quadrant, false);

    if (result == GameInputResult::BackToMenu) {
        board.remove(row, col);
        return MoveResult::BackToMenu;
    }
    if (result == GameInputResult::ExitProgram) {
        board.remove(row, col);
        return MoveResult::ExitProgram;
    }

    result = readGameNumber(
        "Направление (1 — по часовой, 2 — против часовой): ",
        1, 2, direction, false
    );

    if (result == GameInputResult::BackToMenu) {
        board.remove(row, col);
        return MoveResult::BackToMenu;
    }
    if (result == GameInputResult::ExitProgram) {
        board.remove(row, col);
        return MoveResult::ExitProgram;
    }

    board.rotate(quadrant, direction == 1);
    moves++;

    return MoveResult::Completed;
}
