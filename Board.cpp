#include "framework.h"
#include "Board.h"
#include <cstdio>

Board::Board()
{
    resetBoard();
}

void Board::resetBoard()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cells[i][j] = 0;
        }
    }

    for (int n = 0; n < 10; n++)
    {
        usedNumbers[n] = false;
    }
}

void Board::drawBoard()
{
    setcolor(WHITE);

    line(200, 100, 200, 400);
    line(300, 100, 300, 400);

    line(100, 200, 400, 200);
    line(100, 300, 400, 300);
}

void Board::drawNumber(int row, int col, int number)
{
    int x = 140 + col * 100;
    int y = 132 + row * 100;

    char text[4];
    sprintf(text, "%d", number);

    setcolor((number % 2 != 0) ? LIGHTRED : LIGHTGREEN);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    outtextxy(x, y, text);
}

bool Board::makeMove(int row, int col, int number, bool isOddPlayer)
{
    if (row < 0 || row >= 3 || col < 0 || col >= 3)
        return false;

    if (cells[row][col] != 0)
        return false;

    if (number < 1 || number > 9 || usedNumbers[number])
        return false;

    if ((number % 2 != 0) != isOddPlayer)
        return false;

    cells[row][col] = number;
    usedNumbers[number] = true;

    drawNumber(row, col, number);

    return true;
}

bool Board::isNumberUsed(int number) const
{
    if (number < 1 || number > 9)
        return true;

    return usedNumbers[number];
}

bool Board::checkWinner() const
{
    for (int i = 0; i < 3; i++)
    {
        if (cells[i][0] != 0 && cells[i][1] != 0 && cells[i][2] != 0 &&
            cells[i][0] + cells[i][1] + cells[i][2] == 15)
            return true;

        if (cells[0][i] != 0 && cells[1][i] != 0 && cells[2][i] != 0 &&
            cells[0][i] + cells[1][i] + cells[2][i] == 15)
            return true;
    }

    if (cells[0][0] != 0 && cells[1][1] != 0 && cells[2][2] != 0 &&
        cells[0][0] + cells[1][1] + cells[2][2] == 15)
        return true;

    if (cells[0][2] != 0 && cells[1][1] != 0 && cells[2][0] != 0 &&
        cells[0][2] + cells[1][1] + cells[2][0] == 15)
        return true;

    return false;
}

bool Board::isFull() const
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (cells[i][j] == 0)
                return false;
        }
    }

    return true;
}
