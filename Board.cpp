
#include "framework.h"
#include "Board.h"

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
            cells[i][j] = ' ';
        }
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

void Board::drawSymbol(int row, int col, char symbol)
{
    int x = 150 + col * 100;
    int y = 150 + row * 100;

    if (symbol == 'X')
    {
        setcolor(RED);

        line(x - 30, y - 30, x + 30, y + 30);
        line(x + 30, y - 30, x - 30, y + 30);
    }
    else
    {
        setcolor(GREEN);

        circle(x, y, 30);
    }
}

bool Board::makeMove(int row, int col, char symbol)
{
    if (row < 0 || row >= 3 ||
        col < 0 || col >= 3)
        return false;

    if (cells[row][col] != ' ')
        return false;

    cells[row][col] = symbol;

    drawSymbol(row, col, symbol);

    return true;
}

char Board::checkWinner()
{
    for (int i = 0; i < 3; i++)
    {
        if (cells[i][0] != ' ' &&
            cells[i][0] == cells[i][1] &&
            cells[i][1] == cells[i][2])
            return cells[i][0];

        if (cells[0][i] != ' ' &&
            cells[0][i] == cells[1][i] &&
            cells[1][i] == cells[2][i])
            return cells[0][i];
    }

    if (cells[0][0] != ' ' &&
        cells[0][0] == cells[1][1] &&
        cells[1][1] == cells[2][2])
        return cells[0][0];

    if (cells[0][2] != ' ' &&
        cells[0][2] == cells[1][1] &&
        cells[1][1] == cells[2][0])
        return cells[0][2];

    return ' ';
}

bool Board::isFull()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (cells[i][j] == ' ')
                return false;
        }
    }

    return true;
}
