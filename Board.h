#pragma once

class Board
{
private:
    int cells[3][3];
    bool usedNumbers[10];

public:
    Board();

    void resetBoard();

    void drawBoard();

    void drawNumber(int row, int col, int number);

    bool makeMove(int row, int col, int number, bool isOddPlayer);

    bool isNumberUsed(int number) const;

    bool checkWinner() const;

    bool isFull() const;
};
