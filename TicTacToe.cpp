#include "framework.h"
#include "TicTacToe.h"
#include <cstdio>
#include <cstring>

TicTacToe::TicTacToe()
    : player1("Player 1 (Odd)", 1, true),
      player2("Player 2 (Even)", 2, false)
{
    currentPlayer = &player1;
    gameOver = false;
    selectedNumber = 1;
}

void TicTacToe::selectFirstAvailableNumber()
{
    selectedNumber = 0;
    for (int num = 1; num <= 9; num++)
    {
        if (!board.isNumberUsed(num) && ((num % 2 != 0) == currentPlayer->isOdd()))
        {
            selectedNumber = num;
            return;
        }
    }
}

void TicTacToe::switchPlayer()
{
    currentPlayer =
        (currentPlayer == &player1)
        ? &player2
        : &player1;
    selectFirstAvailableNumber();
}

void TicTacToe::drawStatus(const char* message)
{
    setcolor(YELLOW);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

    outtextxy(45, 478, "                                  ");
    outtextxy(45, 478, message);
}

void TicTacToe::drawScore()
{
    char buffer[100];

    sprintf(buffer, "P1(Odd): %d  P2(Even): %d  Draw: %d",
        score.getP1Wins(),
        score.getP2Wins(),
        score.getDraws());

    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

    outtextxy(45, 22, "                                  ");
    outtextxy(45, 22, buffer);

    setcolor(LIGHTGRAY);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(165, 56, "Goal: Sum of 3 in a row = 15");
}

void TicTacToe::drawNumberPalette()
{
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

    for (int num = 1; num <= 9; num++)
    {
        int left = 70 + (num - 1) * 40;
        int top = 420;
        int right = left + 36;
        int bottom = top + 36;

        bool used = board.isNumberUsed(num);
        bool belongsToCurrent = ((num % 2 != 0) == currentPlayer->isOdd());
        bool isSelected = (!gameOver && belongsToCurrent && !used && num == selectedNumber);

        if (used)
        {
            setcolor(DARKGRAY);
        }
        else if (isSelected)
        {
            setcolor(YELLOW);
        }
        else if (belongsToCurrent && !gameOver)
        {
            setcolor(WHITE);
        }
        else
        {
            setcolor(DARKGRAY);
        }

        rectangle(left, top, right, bottom);

        char label[4];
        sprintf(label, "%d", num);

        if (used)
        {
            setcolor(DARKGRAY);
        }
        else if (isSelected)
        {
            setcolor(YELLOW);
        }
        else if (belongsToCurrent && !gameOver)
        {
            setcolor((num % 2 != 0) ? LIGHTRED : LIGHTGREEN);
        }
        else
        {
            setcolor(DARKGRAY);
        }

        outtextxy(left + 11, top + 6, label);
    }

    setcolor(LIGHTGRAY);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(90, 512, "Keys 1-9 or click number | R: Restart | Esc: Exit");
}

void TicTacToe::finishGame()
{
    if (board.checkWinner())
    {
        score.addWin(currentPlayer->getId());
        gameOver = true;
        selectedNumber = 0;

        drawStatus(
            currentPlayer->getId() == 1
            ? "Player 1 (Odd) Wins!"
            : "Player 2 (Even) Wins!");
    }
    else if (board.isFull())
    {
        score.addDraw();
        gameOver = true;
        selectedNumber = 0;

        drawStatus("Game Draw!");
    }
    else
    {
        switchPlayer();

        drawStatus(
            currentPlayer->isOdd()
            ? "P1 (Odd) Turn: Pick 1,3,5,7,9"
            : "P2 (Even) Turn: Pick 2,4,6,8");
    }

    drawNumberPalette();
    drawScore();
}

void TicTacToe::restartGame()
{
    board.resetBoard();

    currentPlayer = &player1;
    gameOver = false;
    selectFirstAvailableNumber();

    cleardevice();

    board.drawBoard();
    drawScore();
    drawNumberPalette();

    drawStatus("P1 (Odd) Turn: Pick 1,3,5,7,9");
}

void TicTacToe::startGame()
{
    initwindow(500, 540, "Numerical Tic Tac Toe");

    setbkcolor(BLACK);
    cleardevice();

    selectFirstAvailableNumber();
    board.drawBoard();
    drawScore();
    drawNumberPalette();

    drawStatus("P1 (Odd) Turn: Pick 1,3,5,7,9");

    while (true)
    {
        if (kbhit())
        {
            char key = getch();

            if (key == 27)
                break;

            if (key == 'r' || key == 'R')
                restartGame();

            if (!gameOver && key >= '1' && key <= '9')
            {
                int num = key - '0';
                if (!board.isNumberUsed(num) && ((num % 2 != 0) == currentPlayer->isOdd()))
                {
                    selectedNumber = num;
                    drawNumberPalette();
                }
            }
        }

        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int x, y;

            getmouseclick(WM_LBUTTONDOWN, x, y);

            if (!gameOver && y >= 420 && y <= 456 && x >= 70 && x < 430)
            {
                int index = (x - 70) / 40;
                int offset = (x - 70) % 40;
                if (index >= 0 && index < 9 && offset <= 36)
                {
                    int num = index + 1;
                    if (!board.isNumberUsed(num) && ((num % 2 != 0) == currentPlayer->isOdd()))
                    {
                        selectedNumber = num;
                        drawNumberPalette();
                    }
                }
            }
            else if (!gameOver &&
                     selectedNumber != 0 &&
                     x >= 100 && x < 400 &&
                     y >= 100 && y < 400)
            {
                int col = (x - 100) / 100;
                int row = (y - 100) / 100;

                if (board.makeMove(
                    row,
                    col,
                    selectedNumber,
                    currentPlayer->isOdd()))
                {
                    finishGame();
                }
            }
        }

        delay(10);
    }

    closegraph();
}
