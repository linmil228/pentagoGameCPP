#include "Board.h"
#include "ConsoleColors.h"

#include <iostream>
#include <string>

using namespace std;

// создаём пустое поле 6 на 6
Board::Board() {
    reset();
}

// заполняем поле точками
void Board::reset() {
    cells.assign(6, vector<char>(6, '.'));
}
// выводим поле с координатами и номерами квадрантов
void Board::print() const {
    cout << "\nКвадранты: 1 — верхний левый | 2 — верхний правый\n";
    cout << "           3 — нижний левый  | 4 — нижний правый\n";
    cout << "      1   2   3   4   5   6\n";
    cout << "    ┌───┬───┬───╥───┬───┬───┐\n";

    for (int row = 0; row < 6; row++) {
        cout << " " << row + 1 << "  │";

        for (int col = 0; col < 6; col++) {
            char value = cells[row][col];
            cout << ' ';

            if (value == 'X') {
                cout << Colors::RED << value << Colors::RESET;
            } else if (value == 'O') {
                cout << Colors::BLUE << value << Colors::RESET;
            } else {
                cout << value;
            }

            cout << ' ';

            if (col == 2) {
                cout << "║";
            } else {
                cout << "│";
            }
        }
        cout << '\n';

        if (row == 2) {
            cout << "    ╞═══╪═══╪═══╬═══╪═══╪═══╡\n";
        }
    }

    cout << "    └───┴───┴───╨───┴───┴───┘\n\n";
}
// ставим фишку, если клетка свободна и координаты верные
bool Board::put(int row, int col, char symbol) {
    if (row < 0 || row >= 6 || col < 0 || col >= 6) {
        return false;
    }

    if (cells[row][col] != '.') {
        return false;
    }

    cells[row][col] = symbol;
    return true;
}

// убираем фишку, если игрок не закончил ход
void Board::remove(int row, int col) {
    if (row >= 0 && row < 6 && col >= 0 && col < 6) {
        cells[row][col] = '.';
    }
}
// поворачиваем квадрант на 90 градусов
void Board::rotate(int quadrant, bool clockwise) {
    int startRow = (quadrant >= 3) ? 3 : 0;
    int startCol = (quadrant == 2 || quadrant == 4) ? 3 : 0;
    vector<vector<char>> part(3, vector<char>(3));

    // копируем клетки квадранта, чтобы не потерять их при повороте
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            part[row][col] = cells[startRow + row][startCol + col];
        }
    }

    // при повороте по часовой берём part[2 - col][row]
    // при повороте против часовой берём part[col][2 - row]
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (clockwise) {                
                cells[startRow + row][startCol + col] = part[2 - col][row];
            } else {
                cells[startRow + row][startCol + col] = part[col][2 - row];
            }
        }
    }
}
// проверяем, есть ли пять одинаковых фишек подряд
bool Board::hasFive(char symbol) const {
    const int directions[4][2] = {
        {0, 1},   // по горизонтали
        {1, 0},   // по вертикали
        {1, 1},   // по диагонали вниз и вправо
        {1, -1}   // по диагонали вниз и влево
    };

    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 6; col++) {
            // проверяем пять клеток в каждом направлении
            for (const auto& direction : directions) {
                bool lineFound = true;

                for (int step = 0; step < 5; step++) {
                    int nextRow = row + direction[0] * step;
                    int nextCol = col + direction[1] * step;

                    if (nextRow < 0 || nextRow >= 6 ||
                        nextCol < 0 || nextCol >= 6 ||
                        cells[nextRow][nextCol] != symbol) {
                        lineFound = false;
                        break;
                    }
                }

                if (lineFound) {
                    return true;
                }
            }
        }
    }

    return false;
}
// проверяем, заполнено ли поле
bool Board::full() const {
    for (const auto& row : cells) {
        for (char cell : row) {
            if (cell == '.') {
                return false;
            }
        }
    }

    return true;
}

// считаем фишки на поле
int Board::countPieces() const {
    int count = 0;

    for (const auto& row : cells) {
        for (char cell : row) {
            if (cell == 'X' || cell == 'O') {
                count++;
            }
        }
    }

    return count;
}

// записываем поле в файл
void Board::save(ofstream& file) const {
    for (const auto& row : cells) {
        for (char cell : row) {
            file << cell;
        }
        file << '\n';
    }
}

// читаем поле из файла и проверяем его перед загрузкой
bool Board::load(ifstream& file) {
    vector<vector<char>> loaded(6, vector<char>(6, '.'));

    for (int row = 0; row < 6; row++) {
        string line;

        if (!getline(file, line)) {
            return false;
        }

        // убираем лишний символ конца строки из файла Windows
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (line.size() != 6) {
            return false;
        }

        for (int col = 0; col < 6; col++) {
            if (line[col] != '.' && line[col] != 'X' && line[col] != 'O') {
                return false;
            }

            loaded[row][col] = line[col];
        }
    }

    cells = loaded;
    return true;
}