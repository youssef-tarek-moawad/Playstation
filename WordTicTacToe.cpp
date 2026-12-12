#include "WordTicTacToe.h"

#include <fstream>
#include <algorithm>
#include <cctype>
#include <iostream>

using namespace std;

WordTicTacToe::WordTicTacToe()
    : bgf::Board<char>(3, 3, '.'),
    lastMoveOwner('0')
{
    loadDictionary("dic.txt");
}

void WordTicTacToe::loadDictionary(const string& filename)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cerr << "Error: Could not open dic.txt\n";
        return;
    }

    string word;

    while (file >> word)
    {
        string cleanWord;

        for (char ch : word)
        {
            if (isalpha(static_cast<unsigned char>(ch)))
            {
                cleanWord += static_cast<char>(
                    toupper(static_cast<unsigned char>(ch))
                    );
            }
        }

        if (cleanWord.length() == 3)
            dictionary.insert(cleanWord);
    }

    file.close();
}

bool WordTicTacToe::isValidWord(const string& word) const
{
    return dictionary.find(word) != dictionary.end();
}

bool WordTicTacToe::is_valid_word(const string& word) const
{
    string upperWord = word;

    for (char& ch : upperWord)
    {
        ch = static_cast<char>(
            toupper(static_cast<unsigned char>(ch))
            );
    }

    return isValidWord(upperWord);
}

char WordTicTacToe::get_letter(int row, int col) const
{
    if (!in_bounds(row, col))
        return '\0';

    return board[row][col];
}

bool WordTicTacToe::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();

    char letter = static_cast<char>(
        toupper(static_cast<unsigned char>(move.get_symbol()))
        );

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != '.')
        return false;

    if (n_moves >= 9)
        return false;

    if (letter < 'A' || letter > 'Z')
        return false;

    board[row][col] = letter;

    lastMoveOwner = (n_moves % 2 == 0) ? '1' : '2';

    n_moves++;

    return true;
}

bool WordTicTacToe::hasValidWord() const
{
    const int dx[] = { 0, 1, 1, 1 };
    const int dy[] = { 1, 0, 1, -1 };

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            for (int d = 0; d < 4; d++)
            {
                int endX = i + 2 * dx[d];
                int endY = j + 2 * dy[d];

                if (!in_bounds(endX, endY))
                    continue;

                string word;

                word += board[i][j];
                word += board[i + dx[d]][j + dy[d]];
                word += board[endX][endY];

                if (word.find('.') != string::npos)
                    continue;

                string reversedWord = word;
                reverse(reversedWord.begin(), reversedWord.end());

                if (isValidWord(word) || isValidWord(reversedWord))
                    return true;
            }
        }
    }

    return false;
}

bool WordTicTacToe::is_win(const bgf::Player<char>& player) const
{
    return hasValidWord() &&
        lastMoveOwner == player.get_symbol();
}

bool WordTicTacToe::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && !hasValidWord();
}

vector<bgf::Move<char>>
WordTicTacToe::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    if (n_moves >= 9)
        return moves;

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] == '.')
            {
                for (char letter = 'A'; letter <= 'Z'; letter++)
                {
                    moves.emplace_back(row, col, letter);
                }
            }
        }
    }

    return moves;
}