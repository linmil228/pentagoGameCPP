#pragma once

#include <fstream>
#include <vector>

// игровое поле и действия с ним
class Board {
private:
    std::vector<std::vector<char>> cells;

public:
    Board();

    void reset();
    void print() const;
    bool put(int row, int col, char symbol);
    void remove(int row, int col);
    void rotate(int quadrant, bool clockwise);
    bool hasFive(char symbol) const;
    bool full() const;
    int countPieces() const;
    void save(std::ofstream& file) const;
    bool load(std::ifstream& file);
};