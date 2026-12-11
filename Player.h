#pragma once

#include <string>

// данные игрока
struct Player {
    std::string name;
    char symbol = 'X';
};

// результаты игрока для таблицы рекордов
struct Record {
    std::string name;
    int wins = 0;
    int losses = 0;
};
