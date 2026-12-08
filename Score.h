#pragma once

class Score
{
private:
    int p1Wins;
    int p2Wins;
    int draws;

public:
    Score();

    void addWin(int playerId);
    void addDraw();

    int getP1Wins() const;
    int getP2Wins() const;
    int getDraws() const;
};
