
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

    void switchPlayer();
    void finishGame();
    void restartGame();

    void drawStatus(const char* message);
    void drawScore();

public:
    TicTacToe();

    void startGame();
};
