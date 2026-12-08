#include "Score.h"

Score::Score()
{
    p1Wins = 0;
    p2Wins = 0;
    draws = 0;
}

void Score::addWin(int playerId)
{
    if (playerId == 1)
        p1Wins++;
    else if (playerId == 2)
        p2Wins++;
}

void Score::addDraw()
{
    draws++;
}

int Score::getP1Wins() const
{
    return p1Wins;
}

int Score::getP2Wins() const
{
    return p2Wins;
}

int Score::getDraws() const
{
    return draws;
}
