Игра «Пентаго»

Файлы проекта:
- main.cpp — запуск игры и настройка консоли
- Board.h и Board.cpp — игровое поле и его методы
- Game.h и Game.cpp — меню, ходы, сохранение и правила игры
- Player.h — данные игроков и рекорды
- ConsoleColors.h — цвета текста в консоли

Сборка в Windows через MinGW g++:
g++ -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 -Wall -Wextra -Wpedantic main.cpp Board.cpp Game.cpp -o pentago.exe

Запуск:
./pentago.exe

Сборка в Linux или macOS:
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Board.cpp Game.cpp -o pentago

Запуск:
./pentago

Управление во время игры:
- 0 — прервать партию и вернуться в меню
- q — выйти из программы
- s — сохранить партию перед началом хода

Файлы pentago_save.txt и pentago_records.txt создаются рядом с запущенной программой
