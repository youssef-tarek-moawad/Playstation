#pragma once

#include "Player.h"
#include "Board.h"
#include "Score.h"

class TicTacToe
{
private:
    Player player1;
    Player player2;

    Player* currentPlayer;

    Board board;
    Score score;

    bool gameOver;
    int selectedNumber;

    void switchPlayer();
    void selectFirstAvailableNumber();
    void finishGame();
    void restartGame();

    void drawStatus(const char* message);
    void drawScore();
    void drawNumberPalette();

public:
    TicTacToe();

    void startGame();
};
