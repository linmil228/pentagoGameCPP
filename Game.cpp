#include "Game.h"
#include "ConsoleColors.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <thread>

using namespace std;

namespace {
    const string SAVE_FILE = "pentago_save.txt";
    const string RECORDS_FILE = "pentago_records.txt";

    // показываем надпись постепенно, не разрывая символы UTF-8
    void printAnimatedLines(const vector<string>& lines, int delay, bool rainbow) {
        const string rainbowColors[] = {
            "\033[31m", "\033[33m", "\033[32m",
            "\033[36m", "\033[34m", "\033[35m"
        };

        cout << '\n';

        for (const string& line : lines) {
            size_t position = 0;
            int colorIndex = 0;

            while (position < line.size()) {
                unsigned char firstByte = static_cast<unsigned char>(line[position]);
                size_t charLength = 1;

                if ((firstByte & 0xE0) == 0xC0) {
                    charLength = 2;
                } else if ((firstByte & 0xF0) == 0xE0) {
                    charLength = 3;
                } else if ((firstByte & 0xF8) == 0xF0) {
                    charLength = 4;
                }

                string symbol = line.substr(position, charLength);

                if (rainbow && symbol != " ") {
                    cout << rainbowColors[colorIndex % 6];
                    colorIndex++;
                } else if (!rainbow) {
                    cout << Colors::YELLOW;
                }

                cout << symbol;
                cout.flush();
                this_thread::sleep_for(chrono::milliseconds(delay));
                position += charLength;
            }

            cout << Colors::RESET << '\n';
        }
    }

    // собираем большое слово FRIENDSHIP из символов
    vector<string> makeFriendshipArt() {
        const vector<vector<string>> letters = {
            {"#####", "#....", "#....", "####.", "#....", "#....", "#...."}, // F
            {"####.", "#...#", "#...#", "####.", "#.#..", "#..#.", "#...#"}, // R
            {"#####", "..#..", "..#..", "..#..", "..#..", "..#..", "#####"}, // I
            {"#####", "#....", "#....", "####.", "#....", "#....", "#####"}, // E
            {"#...#", "##..#", "#.#.#", "#..##", "#...#", "#...#", "#...#"}, // N
            {"####.", "#...#", "#...#", "#...#", "#...#", "#...#", "####."}, // D
            {".####", "#....", "#....", ".###.", "....#", "....#", "####."}, // S
            {"#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"}, // H
            {"#####", "..#..", "..#..", "..#..", "..#..", "..#..", "#####"}, // I
            {"####.", "#...#", "#...#", "####.", "#....", "#....", "#...."}  // P
        };

        vector<string> art(7);

        for (int row = 0; row < 7; row++) {
            for (const auto& letter : letters) {
                art[row] += letter[row];
                art[row] += ' ';
            }
        }

        return art;
    }

    // анимация победы с рисунком из сообщения
    void showVictoryAnimation(const Player& winner) {
        const vector<string> art = {
            "██╗     ██╗██████╗  ██████╗██████████╗  ████╗  ██████╗  ██╗     ██╗",
            "██║     ██║╚═██╔═╝██╔═════╝╚═══██╔═══╝██╔═══██╗██╔═══██╗╚═██╗ ██╔═╝",
            "██║     ██║  ██║  ██║          ██║    ██║   ██║██████╔═╝  ╚═██╔═╝",
            "╚═██╗ ██╔═╝  ██║  ██║          ██║    ██║   ██║██╔═██║      ██║",
            "  ╚═██╔═╝  ██████╗╚═██████╗    ██║    ╚═████╔═╝██║ ╚═██╗    ██║",
            "    ╚═╝    ╚═════╝  ╚═════╝    ╚═╝      ╚═══╝  ╚═╝   ╚═╝    ╚═╝"
        };

        printAnimatedLines(art, 7, false);
        cout << Colors::YELLOW << "\nПОБЕДА!\n" << Colors::RESET;
        cout << Colors::GREEN << "Победитель: " << winner.name
             << " (" << winner.symbol << ")\n" << Colors::RESET;
    }

    // радужная анимация для ничьей
    void showFriendshipAnimation() {
        printAnimatedLines(makeFriendshipArt(), 3, true);
        cout << Colors::YELLOW << "\nFRIENDSHIP!\n" << Colors::RESET;
        cout << "Ничья! Главное, что сыграли вместе :)\n";
    }
}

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

// сохраняем незаконченную игру в файл
bool Game::saveGame() const {
    ofstream file(SAVE_FILE);

    if (!file) {
        cout << Colors::RED << "Не удалось сохранить игру.\n" << Colors::RESET;
        return false;
    }

    file << "PENTAGO_SAVE_1\n";
    file << first.name << '\n';
    file << second.name << '\n';
    file << currentPlayer << ' ' << moves << '\n';
    board.save(file);

    if (!file) {
        cout << Colors::RED << "При записи файла произошла ошибка.\n" << Colors::RESET;
        return false;
    }

    cout << Colors::GREEN << "Игра сохранена в файл " << SAVE_FILE << ".\n" << Colors::RESET;
    return true;
}

// проверяем сохранение перед загрузкой
bool Game::loadGame() {
    ifstream file(SAVE_FILE);

    if (!file) {
        cout << Colors::RED << "Файл сохранения не найден.\n" << Colors::RESET;
        return false;
    }

    string version;
    string firstName;
    string secondName;
    string moveLine;

    if (!getline(file, version) ||
        !getline(file, firstName) || !getline(file, secondName) ||
        !getline(file, moveLine)) {
        cout << Colors::RED << "Файл сохранения повреждён.\n" << Colors::RESET;
        return false;
    }

    if (!version.empty() && version.back() == '\r') {
        version.pop_back();
    }
    if (!moveLine.empty() && moveLine.back() == '\r') {
        moveLine.pop_back();
    }

    if (version != "PENTAGO_SAVE_1") {
        cout << Colors::RED << "Версия файла сохранения не поддерживается.\n" << Colors::RESET;
        return false;
    }

    if (!firstName.empty() && firstName.back() == '\r') {
        firstName.pop_back();
    }
    if (!secondName.empty() && secondName.back() == '\r') {
        secondName.pop_back();
    }

    int loadedPlayer = -1;
    int loadedMoves = -1;
    stringstream moveInput(moveLine);
    char extra;

    if (firstName.empty() || secondName.empty() ||
        !(moveInput >> loadedPlayer >> loadedMoves) ||
        (moveInput >> extra) ||
        (loadedPlayer != 0 && loadedPlayer != 1) ||
        loadedMoves < 0 || loadedMoves >= 36) {
        cout << Colors::RED << "Данные сохранения некорректны.\n" << Colors::RESET;
        return false;
    }

    Board loadedBoard;
    if (!loadedBoard.load(file)) {
        cout << Colors::RED << "Игровое поле в файле повреждено.\n" << Colors::RESET;
        return false;
    }

    // проверяем число фишек и чей сейчас ход
    if (loadedBoard.countPieces() != loadedMoves ||
        loadedPlayer != loadedMoves % 2 ||
        loadedBoard.hasFive('X') || loadedBoard.hasFive('O') ||
        loadedBoard.full()) {
        cout << Colors::RED << "Это сохранение уже завершённой или некорректной партии.\n"
             << Colors::RESET;
        return false;
    }

    first.name = firstName;
    first.symbol = 'X';
    second.name = secondName;
    second.symbol = 'O';
    currentPlayer = loadedPlayer;
    moves = loadedMoves;
    board = loadedBoard;
    gameReady = true;

    cout << Colors::GREEN << "Игра загружена.\n" << Colors::RESET;
    return true;
}

// ищем игрока в таблице или добавляем его
Record& Game::findOrCreateRecord(const string& name) {
    for (auto& record : records) {
        if (record.name == name) {
            return record;
        }
    }

    Record newRecord;
    newRecord.name = name;
    records.push_back(newRecord);
    return records.back();
}

// сохраняем рекорды в файл
void Game::saveRecords() const {
    ofstream file(RECORDS_FILE);

    if (!file) {
        cout << Colors::RED << "Не удалось сохранить таблицу рекордов.\n" << Colors::RESET;
        return;
    }

    for (const auto& record : records) {
        file << record.name << '\n';
        file << record.wins << ' ' << record.losses << '\n';
    }
}

// читаем рекорды из файла при запуске
void Game::loadRecords() {
    ifstream file(RECORDS_FILE);

    if (!file) {
        return;
    }

    records.clear();

    string name;
    while (getline(file, name)) {
        if (!name.empty() && name.back() == '\r') {
            name.pop_back();
        }

        if (name.empty()) {
            continue;
        }

        int wins;
        int losses;

        if (!(file >> wins >> losses)) {
            break;
        }

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        if (wins < 0 || losses < 0) {
            continue;
        }

        Record record;
        record.name = name;
        record.wins = wins;
        record.losses = losses;
        records.push_back(record);
    }
}

// добавляем победу и поражение игрокам и сохраняем рекорды
void Game::updateRecords(const string& winnerName, const string& loserName) {
    Record& winnerRecord = findOrCreateRecord(winnerName);
    winnerRecord.wins++;

    Record& loserRecord = findOrCreateRecord(loserName);
    loserRecord.losses++;

    saveRecords();
}

// выводим до десяти игроков с наибольшим числом побед
void Game::showRecords() const {
    if (records.empty()) {
        cout << "\nПока нет завершённых партий и рекордов.\n\n";
        return;
    }

    vector<Record> sortedRecords = records;

    sort(sortedRecords.begin(), sortedRecords.end(),
        [](const Record& firstRecord, const Record& secondRecord) {
            if (firstRecord.wins != secondRecord.wins) {
                return firstRecord.wins > secondRecord.wins;
            }
            return firstRecord.losses < secondRecord.losses;
        });

    // считаем длину текста по символам, чтобы русские буквы не сбивали таблицу
    auto textLength = [](const string& value) {
        int length = 0;

        for (unsigned char symbol : value) {
            if ((symbol & 0xC0) != 0x80) {
                length++;
            }
        }

        return length;
    };

    // добавляем пробелы для ровных колонок
    auto padRight = [&](const string& value, int width) {
        int spaces = width - textLength(value);
        return value + string(spaces > 0 ? spaces : 0, ' ');
    };

    auto padLeft = [&](const string& value, int width) {
        int spaces = width - textLength(value);
        return string(spaces > 0 ? spaces : 0, ' ') + value;
    };

    const int placeWidth = 6;
    const int winsWidth = 8;
    const int lossesWidth = 12;
    int playerWidth = textLength("Игрок");

    // подбираем ширину колонки под самое длинное имя
    for (const auto& record : sortedRecords) {
        int nameLength = textLength(record.name);

        if (nameLength > playerWidth) {
            playerWidth = nameLength;
        }
    }

    if (playerWidth < 18) {
        playerWidth = 18;
    }

    auto printBorder = [&]() {
        cout << "+"
             << string(placeWidth + 2, '-') << "+"
             << string(playerWidth + 2, '-') << "+"
             << string(winsWidth + 2, '-') << "+"
             << string(lossesWidth + 2, '-') << "+\n";
    };

    cout << "\n" << Colors::YELLOW
         << "========== ТАБЛИЦА РЕКОРДОВ ==========\n"
         << Colors::RESET;

    printBorder();

    cout << "| " << padRight("Место", placeWidth)
         << " | " << padRight("Игрок", playerWidth)
         << " | " << padRight("Победы", winsWidth)
         << " | " << padRight("Поражения", lossesWidth)
         << " |\n";

    printBorder();

    int limit = static_cast<int>(sortedRecords.size());

    if (limit > 10) {
        limit = 10;
    }

    for (int i = 0; i < limit; i++) {
        cout << "| " << padLeft(to_string(i + 1), placeWidth)
             << " | " << padRight(sortedRecords[i].name, playerWidth)
             << " | " << padLeft(to_string(sortedRecords[i].wins), winsWidth)
             << " | " << padLeft(to_string(sortedRecords[i].losses), lossesWidth)
             << " |\n";
    }

    printBorder();
    cout << '\n';
}

// проверяем, есть ли победитель или ничья
bool Game::checkGameEnd() {
    bool firstWon = board.hasFive('X');
    bool secondWon = board.hasFive('O');

    board.print();

    if (firstWon && secondWon) {
        gameReady = false;
        showFriendshipAnimation();
        return true;
    }

    if (firstWon || secondWon) {
        Player& winner = firstWon ? first : second;
        Player& loser = firstWon ? second : first;

        updateRecords(winner.name, loser.name);
        showVictoryAnimation(winner);
        gameReady = false;
        return true;
    }

    if (board.full()) {
        gameReady = false;
        showFriendshipAnimation();
        return true;
    }

    return false;
}

// играем, пока партия не закончится или игрок не выйдет
Game::PlayResult Game::play() {
    while (true) {
        cout << "\n" << Colors::YELLOW << "===== ПЕНТАГО =====" << Colors::RESET << "\n";
        board.print();

        MoveResult result = makeMove();

        if (result == MoveResult::BackToMenu || result == MoveResult::Saved) {
            return PlayResult::Paused;
        }

        if (result == MoveResult::ExitProgram) {
            return PlayResult::ExitProgram;
        }

        if (result == MoveResult::Retry) {
            continue;
        }

        if (checkGameEnd()) {
            return PlayResult::Finished;
        }

        currentPlayer = 1 - currentPlayer;
    }
}

// загружаем рекорды и показываем меню
void Game::run() {
    first.symbol = 'X';
    second.symbol = 'O';
    loadRecords();

    while (true) {
        cout << "\n" << Colors::YELLOW << "===== ПЕНТАГО =====" << Colors::RESET << "\n";
        cout << "1. Ввести имена игроков\n";
        cout << "2. Начать / продолжить игру\n";
        cout << "3. Загрузить сохранённую игру\n";
        cout << "4. Показать рекорды\n";
        cout << "5. Выход\n";

        int choice;
        if (!readMenuChoice(choice)) {
            cout << "До свидания!\n";
            return;
        }

        if (choice == 1) {
            if (!choosePlayers()) {
                cout << "До свидания!\n";
                return;
            }
        } else if (choice == 2) {
            if (!gameReady) {
                cout << Colors::RED << "Сначала введите имена игроков или загрузите игру.\n"
                     << Colors::RESET;
                continue;
            }

            PlayResult result = play();

            if (result == PlayResult::ExitProgram) {
                cout << "До свидания!\n";
                return;
            }
        } else if (choice == 3) {
            if (loadGame()) {
                PlayResult result = play();

                if (result == PlayResult::ExitProgram) {
                    cout << "До свидания!\n";
                    return;
                }
            }
        } else if (choice == 4) {
            showRecords();
        } else if (choice == 5) {
            cout << "До свидания!\n";
            return;
        }
    }
}
