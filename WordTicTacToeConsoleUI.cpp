#include "WordTicTacToeConsoleUI.h"

#include <iostream>
#include <limits>
#include <cctype>
#include <memory>

using namespace std;

WordTicTacToeConsoleUI::WordTicTacToeConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}


// Create the two players
array<shared_ptr<bgf::Player<char>>, 2>
WordTicTacToeConsoleUI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    cout << "\n===== WORD TIC TAC TOE =====\n";

    string player1Name = prompt_player_name("Player 1");

    // Player 1 is human and uses internal symbol '1'.
    players[0] = make_shared<bgf::Player<char>>(
        player1Name, '1', bgf::PlayerType::HUMAN
    );

    cout << "\nChoose Player 2 type:\n"
        << "1. Human\n"
        << "2. Random Computer\n"
        << "3. Smart AI\n"
        << "> ";

    int choice;

    while (!(cin >> choice) || choice < 1 || choice > 3)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid choice. Enter 1, 2, or 3: ";
    }

    if (choice == 1)
    {
        string player2Name = prompt_player_name("Player 2");

        players[1] = make_shared<bgf::Player<char>>(
            player2Name, '2', bgf::PlayerType::HUMAN
        );
    }
    else if (choice == 2)
    {
        players[1] = make_shared<bgf::RandomPlayer<char>>(
            "Random Computer", '2'
        );
    }
    else
    {
        cout << "\nChoose AI difficulty:\n"
            << "1. Easy\n"
            << "2. Medium\n"
            << "3. Hard\n"
            << "> ";

        int level;

        while (!(cin >> level) || level < 1 || level > 3)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid choice. Enter 1, 2, or 3: ";
        }

        WordTicTacToeAI::Difficulty difficulty;

        if (level == 1)
            difficulty = WordTicTacToeAI::EASY;
        else if (level == 2)
            difficulty = WordTicTacToeAI::MEDIUM;
        else
            difficulty = WordTicTacToeAI::HARD;

        players[1] = make_shared<WordTicTacToeAI>(
            "Smart AI", '2', difficulty
        );
    }

    return players;
}


// Get a move from a human player
optional<bgf::Move<char>>
WordTicTacToeConsoleUI::get_human_move(
    const bgf::Player<char>& player
)
{
    int row, col;
    char letter;

    cout << "\n" << player.get_name() << "'s turn.\n";

    cout << "Enter row (0-2): ";

    while (!(cin >> row) || row < 0 || row > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid row. Enter a number from 0 to 2: ";
    }

    cout << "Enter column (0-2): ";

    while (!(cin >> col) || col < 0 || col > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid column. Enter a number from 0 to 2: ";
    }

    cout << "Enter a letter (A-Z): ";

    while (!(cin >> letter) ||
        !isalpha(static_cast<unsigned char>(letter)))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid letter. Enter an English letter: ";
    }

    letter = static_cast<char>(
        toupper(static_cast<unsigned char>(letter))
        );

    return bgf::Move<char>(row, col, letter);
}