
#pragma once

class Board
{
private:
    char cells[3][3];

public:
    Board();

    void resetBoard();

    void drawBoard();

    void drawSymbol(int row, int col, char symbol);

    bool makeMove(int row, int col, char symbol);

    char checkWinner();

    bool isFull();
};
