#pragma once

class Score
{
private:
    int xWins;
    int oWins;
    int draws;

public:
    Score();

    void addWin(char symbol);
    void addDraw();

    int getXWins() const;
    int getOWins() const;
    int getDraws() const;
};