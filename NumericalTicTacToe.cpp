#include "NumericalTicTacToe.h"

NumericalTicTacToe::NumericalTicTacToe()
{
    ResetGame();
}

void NumericalTicTacToe::ResetGame()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            board[i][j] = 0;
        }
    }

    player1Numbers = { 1, 3, 5, 7, 9 };
    player2Numbers = { 2, 4, 6, 8 };
}

void NumericalTicTacToe::DisplayBoard()
{
    cout << "\n";

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == 0)
                cout << "   ";
            else
                cout << " " << board[i][j] << " ";

            if (j < 2)
                cout << "|";
        }

        cout << "\n";

        if (i < 2)
            cout << "-----------\n";
    }

    cout << "\n";
}

void NumericalTicTacToe::DisplayNumbers(int player)
{
    vector<int> numbers = GetAvailableNumbers(player);

    cout << "Available numbers: ";

    for (int n : numbers)
        cout << n << " ";

    cout << "\n";
}

vector<int> NumericalTicTacToe::GetAvailableNumbers(int player)
{
    return (player == 1) ? player1Numbers : player2Numbers;
}

bool NumericalTicTacToe::PlaceNumber(
    int row, int col, int number, int player)
{
    if (row < 0 || row >= 3 || col < 0 || col >= 3)
        return false;

    if (board[row][col] != 0)
        return false;

    if (player != 1 && player != 2)
        return false;

    vector<int>& numbers =
        (player == 1) ? player1Numbers : player2Numbers;

    for (int i = 0; i < numbers.size(); i++)
    {
        if (numbers[i] == number)
        {
            board[row][col] = number;
            numbers.erase(numbers.begin() + i);
            return true;
        }
    }

    return false;
}

bool NumericalTicTacToe::CheckWinner()
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] != 0 &&
            board[i][1] != 0 &&
            board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15)
            return true;

        if (board[0][i] != 0 &&
            board[1][i] != 0 &&
            board[2][i] != 0 &&
            board[0][i] + board[1][i] + board[2][i] == 15)
            return true;
    }

    if (board[0][0] != 0 &&
        board[1][1] != 0 &&
        board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15)
        return true;

    if (board[0][2] != 0 &&
        board[1][1] != 0 &&
        board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15)
        return true;

    return false;
}

bool NumericalTicTacToe::IsBoardFull()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == 0)
                return false;
        }
    }

    return true;
}