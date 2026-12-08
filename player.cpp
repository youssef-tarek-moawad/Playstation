#include "Player.h"

Player::Player(string name, int id, bool oddPlayer)
{
    this->name = name;
    this->id = id;
    this->oddPlayer = oddPlayer;
}

string Player::getName() const
{
    return name;
}

int Player::getId() const
{
    return id;
}

bool Player::isOdd() const
{
    return oddPlayer;
}
