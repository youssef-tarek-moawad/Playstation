#include "5by5ConsoleUI.h"

#include <iostream>
#include <limits>
#include <cctype>

using namespace std;

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(2)
{
}


// Read a valid number
int readChoice(int min, int max)
{
    int choice;

    while (!(cin >> choice) || choice < min || choice > max)
    {
        cout << "Invalid choice. Try again: ";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return choice;
}


// Setup players
array<shared_ptr<bgf::Player<char>>, 2>
FiveByFiveConsoleUI::setup_players()
{
    string player1Name;
    string player2Name;

    cout << "\n===== 5x5 Tic-Tac-Toe =====\n";

    // Player 1 name
    cout << "\nEnter your name: ";
    getline(cin >> ws, player1Name);


    // Choose opponent
    cout << "\nChoose your opponent:\n";
    cout << "1. Another Human\n";
    cout << "2. Random Computer\n";
    cout << "3. Smart AI\n";
    cout << "Choice: ";

    int opponentChoice = readChoice(1, 3);


    // Determine AI difficulty before choosing symbols
    AIDifficulty difficulty = AIDifficulty::EASY;

    if (opponentChoice == 3)
    {
        cout << "\nChoose AI Difficulty:\n";
        cout << "1. Easy\n";
        cout << "2. Medium\n";
        cout << "3. Hard\n";
        cout << "Choice: ";

        int difficultyChoice = readChoice(1, 3);

        if (difficultyChoice == 1)
            difficulty = AIDifficulty::EASY;
        else if (difficultyChoice == 2)
            difficulty = AIDifficulty::MEDIUM;
        else
            difficulty = AIDifficulty::HARD;
    }


    // Ask for second player's name if playing with another human
    if (opponentChoice == 1)
    {
        cout << "\nEnter Player 2 name: ";
        getline(cin >> ws, player2Name);
    }


    // Choose symbol AFTER opponent and difficulty
    char symbol1;

    cout << "\nChoose your symbol (X or O): ";
    cin >> symbol1;

    symbol1 = static_cast<char>(
        toupper(static_cast<unsigned char>(symbol1))
        );

    while (symbol1 != 'X' && symbol1 != 'O')
    {
        cout << "Invalid symbol. Please enter X or O: ";
        cin >> symbol1;

        symbol1 = static_cast<char>(
            toupper(static_cast<unsigned char>(symbol1))
            );
    }

    char symbol2 = (symbol1 == 'X') ? 'O' : 'X';


    // Create players
    shared_ptr<bgf::Player<char>> player1;
    shared_ptr<bgf::Player<char>> player2;

    // Another Human
    if (opponentChoice == 1)
    {
        player1 = make_shared<bgf::Player<char>>(
            player1Name, symbol1, bgf::PlayerType::HUMAN
        );

        player2 = make_shared<bgf::Player<char>>(
            player2Name, symbol2, bgf::PlayerType::HUMAN
        );
    }

    // Random Computer
    else if (opponentChoice == 2)
    {
        player1 = make_shared<bgf::Player<char>>(
            player1Name, symbol1, bgf::PlayerType::HUMAN
        );

        player2 = make_shared<bgf::RandomPlayer<char>>(
            "Random Computer", symbol2
        );
    }

    // Smart AI
    else
    {
        player1 = make_shared<bgf::Player<char>>(
            player1Name, symbol1, bgf::PlayerType::HUMAN
        );

        player2 = make_shared<FiveByFiveSmartAI>(
            "Smart AI", symbol2, difficulty
        );
    }


    // X always starts first
    if (symbol1 == 'X')
        return { player1, player2 };

    return { player2, player1 };
}


// Get human move
optional<bgf::Move<char>>
FiveByFiveConsoleUI::get_human_move(
    const bgf::Player<char>& player)
{
    int row, col;

    cout << "\n" << player.get_name()
        << " (" << player.get_symbol() << ")";

    cout << "\nEnter row and column (0-4): ";

    if (!(cin >> row >> col))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return bgf::Move<char>(
        row, col, player.get_symbol()
    );
}