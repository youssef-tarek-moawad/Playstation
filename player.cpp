
#include "Player.h"

Player::Player(string name, char symbol)
{
    this->name = name;
    this->symbol = symbol;
}

string Player::getName() const
{
    return name;
}

char Player::getSymbol() const
{
    return symbol;
}
