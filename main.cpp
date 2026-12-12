#include <iostream>
#include <memory>
#include <limits>

#include "NumericalTicTacToe.h"
#include "InfinityTicTacToe.h"

using namespace std;

void play_numerical()
{
    NumericalTicTacToe game;

    int player = 1;
    int row, col, number;

    cout << "\n=== NUMERICAL TIC TAC TOE ===\n";
    cout << "Player 1 uses ODD numbers.\n";
    cout << "Player 2 uses EVEN numbers.\n";
    cout << "Make a line with sum = 15!\n";

    while (!game.IsBoardFull())
    {
        game.DisplayBoard();
        game.DisplayNumbers(player);

        cout << "Player " << player << " turn\n";

        cout << "Enter row (1-3): ";

        if (!(cin >> row))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        cout << "Enter column (1-3): ";

        if (!(cin >> col))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        cout << "Choose your number: ";

        if (!(cin >> number))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        if (!game.PlaceNumber(row - 1, col - 1, number, player))
        {
            cout << "Invalid move! Try again.\n";
            continue;
        }

        if (game.CheckWinner())
        {
            game.DisplayBoard();
            cout << "Player " << player << " WINS!\n";
            return;
        }

        player = (player == 1) ? 2 : 1;
    }

    game.DisplayBoard();
    cout << "DRAW! No winner.\n";
}

void play_infinity()
{
    auto ui = make_shared<InfinityTicTacToeUI>();

    auto players = ui->setup_players();

    auto board = make_shared<InfinityTicTacToeBoard>(
        players[0]->get_symbol()
    );

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}

int main()
{
    int choice;

    do
    {
        cout << "\n========== BOARD GAMES ==========\n";
        cout << "1. Numerical Tic-Tac-Toe\n";
        cout << "2. Infinity Tic-Tac-Toe\n";
        cout << "0. Exit\n";
        cout << "Choose a game: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice!\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            play_numerical();
            break;

        case 2:
            play_infinity();
            break;

        case 0:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}