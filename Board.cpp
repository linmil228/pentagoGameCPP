#include "Board.h"

#include <iostream>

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
    cout << "\nКвадранты: 1 — верхний левый, 2 — верхний правый,\n";
    cout << "           3 — нижний левый, 4 — нижний правый.\n";
    cout << "             1 2 3   4 5 6\n";
    cout << "           -----------------\n";

    for (int row = 0; row < 6; row++) {
        cout << "       " << row + 1 << " | ";
        for (int col = 0; col < 6; col++) {
            char value = cells[row][col];

            if (value == 'X') {
                cout << value;
            } else if (value == 'O') {
                cout << value;
            } else {
                cout << value;
            }

            if (col == 2) {
                cout << " | ";
            } else {
                cout << ' ';
            }
        }
        cout << '\n';

        if (row == 2) {
            cout << "           -----------------\n";
        }
    }

    cout << '\n';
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
