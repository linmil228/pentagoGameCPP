#pragma once

#include "Board.h"
#include "Player.h"

#include <string>
#include <vector>

// логика игры, меню и сохранения
class Game {
private:
    Board board;
    Player first;
    Player second;
    int currentPlayer = 0;
    int moves = 0;
    bool gameReady = false;
    std::vector<Record> records;

    // варианты ввода во время игры
    enum class GameInputResult {
        Number,
        BackToMenu,
        ExitProgram,
        SaveGame
    };

    // варианты завершения хода
    enum class MoveResult {
        Completed,
        Retry,
        BackToMenu,
        ExitProgram,
        Saved
    };

    // варианты завершения игрового цикла
    enum class PlayResult {
        Finished,
        Paused,
        ExitProgram
    };

    bool readMenuChoice(int& choice);
    GameInputResult readGameNumber(
        const std::string& message,
        int minValue,
        int maxValue,
        int& value,
        bool allowSave
    );
    bool choosePlayers();
    bool saveGame() const;
    bool loadGame();
    Record& findOrCreateRecord(const std::string& name);
    void saveRecords() const;
    void loadRecords();
    void updateRecords(const std::string& winnerName, const std::string& loserName);
    void showRecords() const;
    MoveResult makeMove();
    bool checkGameEnd();
    PlayResult play();

public:
    void run();
};
