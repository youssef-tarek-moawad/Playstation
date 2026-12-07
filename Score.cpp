#include "Score.h"

Score::Score()
{
    xWins = 0;
    oWins = 0;
    draws = 0;
}

void Score::addWin(char symbol)
{
    if (symbol == 'X')
        xWins++;
    else if (symbol == 'O')
        oWins++;
}

void Score::addDraw()
{
    draws++;
}

int Score::getXWins() const
{
    return xWins;
}

int Score::getOWins() const
{
    return oWins;
}

int Score::getDraws() const
{
    return draws;
}