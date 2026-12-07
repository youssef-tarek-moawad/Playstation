
#pragma once
#include <string>
using namespace std;

class Player
{
private:
    string name;
    char symbol;

public:
    Player(string name, char symbol);

    string getName() const;
    char getSymbol() const;
};
