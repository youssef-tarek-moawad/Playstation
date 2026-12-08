#pragma once
#include <string>
using namespace std;

class Player
{
private:
    string name;
    int id;
    bool oddPlayer;

public:
    Player(string name, int id, bool oddPlayer);

    string getName() const;
    int getId() const;
    bool isOdd() const;
};
