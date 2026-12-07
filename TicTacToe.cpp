
#include "framework.h"
#include "TicTacToe.h"
#include <cstdio>
#include <cstring>

TicTacToe::TicTacToe()
    : player1("Player 1", 'X'),
      player2("Player 2", 'O')
{
    currentPlayer = &player1;
    gameOver = false;
}

void TicTacToe::switchPlayer()
{
    currentPlayer =
        (currentPlayer == &player1)
        ? &player2
        : &player1;
}

void TicTacToe::drawStatus(const char* message)
{
    setcolor(YELLOW);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

    outtextxy(100, 450, (char*)message);
}

void TicTacToe::drawScore()
{
    char buffer[100];

    sprintf(buffer, "X: %d  O: %d  Draw: %d",
        score.getXWins(),
        score.getOWins(),
        score.getDraws());

    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

    outtextxy(100, 30, buffer);
}

void TicTacToe::finishGame()
{
    char winner = board.checkWinner();

    if (winner != ' ')
    {
        score.addWin(winner);

        drawStatus(
            winner == 'X'
            ? "Player X Wins!"
            : "Player O Wins!");

        gameOver = true;
    }
    else if (board.isFull())
    {
        score.addDraw();

        drawStatus("Game Draw!");

        gameOver = true;
    }
    else
    {
        switchPlayer();

        drawStatus(
            currentPlayer->getSymbol() == 'X'
            ? "Player X Turn"
            : "Player O Turn");
    }

    drawScore();
}

void TicTacToe::restartGame()
{
    board.resetBoard();

    currentPlayer = &player1;
    gameOver = false;

    cleardevice();

    board.drawBoard();
    drawScore();

    drawStatus("Player X Turn");
}

void TicTacToe::startGame()
{
    initwindow(500, 520, "Tic Tac Toe OOP");

    setbkcolor(BLACK);
    cleardevice();

    board.drawBoard();
    drawScore();

    drawStatus("Player X Turn");

    while (true)
    {
        if (kbhit())
        {
            char key = getch();

            if (key == 27)
                break;

            if (key == 'r' || key == 'R')
                restartGame();
        }

        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int x, y;

            getmouseclick(WM_LBUTTONDOWN, x, y);

            if (!gameOver &&
                x >= 100 && x < 400 &&
                y >= 100 && y < 400)
            {
                int col = (x - 100) / 100;
                int row = (y - 100) / 100;

                if (board.makeMove(
                    row,
                    col,
                    currentPlayer->getSymbol()))
                {
                    finishGame();
                }
            }
        }

        delay(10);
    }

    closegraph();
}
