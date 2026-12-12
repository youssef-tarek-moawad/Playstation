#pragma once
#include <iostream>
#include <vector>
using namespace std;

class NumericalTicTacToe
{
private:
    int board[3][3];
    vector<int> player1Numbers;
    vector<int> player2Numbers;

public:
    NumericalTicTacToe();

    void ResetGame();
    void DisplayBoard();
    void DisplayNumbers(int player);

    bool PlaceNumber(int row, int col, int number, int player);
    bool CheckWinner();
    bool IsBoardFull();

    vector<int> GetAvailableNumbers(int player);
};