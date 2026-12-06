#include "InfinityTicTacToe.h"
#include <iostream>
#include <limits>

// Constructor
InfinityTicTacToeBoard::InfinityTicTacToeBoard(char first_symbol)
    : bgf::Board<char>(3, 3, '.'), next_symbol(first_symbol)
{
}

// Update Board
bool InfinityTicTacToeBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    // Check boundaries
    if (!in_bounds(x, y))
        return false;

    // Check if cell is empty
    if (board[x][y] != '.')
        return false;

    // Check symbol
    if (symbol != 'X' && symbol != 'O')
        return false;

    // Check player's turn
    if (symbol != next_symbol)
        return false;

    // Select the player's move history
    std::deque<std::pair<int, int>>* moves;

    if (symbol == 'X')
        moves = &x_moves;
    else
        moves = &o_moves;

    // Remove the oldest mark if player already has 3 marks
    if (moves->size() == 3)
    {
        int old_x = moves->front().first;
        int old_y = moves->front().second;

        board[old_x][old_y] = '.';

        moves->pop_front();
    }

    // Place the new mark
    board[x][y] = symbol;

    // Save the new position
    moves->push_back({ x, y });

    // Switch turn
    next_symbol = (symbol == 'X') ? 'O' : 'X';

    n_moves++;

    return true;
}

// Check Winner
bool InfinityTicTacToeBoard::is_win(
    const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    // Check rows
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol)
            return true;
    }

    // Check columns
    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] == symbol &&
            board[1][j] == symbol &&
            board[2][j] == symbol)
            return true;
    }

    // Check first diagonal
    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol)
        return true;

    // Check second diagonal
    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
        return true;

    return false;
}

// Check Draw
bool InfinityTicTacToeBoard::is_draw(
    const bgf::Player<char>& player) const
{
    return false;
}

// UI Constructor
InfinityTicTacToeUI::InfinityTicTacToeUI()
    : bgf::ConsoleUI<char>(3)
{
}

// Setup Players
std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityTicTacToeUI::setup_players()
{
    char first_symbol;

    std::cout << "Player 1, choose your symbol (X or O): ";
    std::cin >> first_symbol;

    while (first_symbol != 'X' && first_symbol != 'O' &&
        first_symbol != 'x' && first_symbol != 'o')
    {
        std::cout << "Invalid choice! Choose X or O: ";
        std::cin >> first_symbol;
    }

    if (first_symbol == 'x')
        first_symbol = 'X';

    if (first_symbol == 'o')
        first_symbol = 'O';

    char second_symbol = (first_symbol == 'X') ? 'O' : 'X';
    std::cout << "Player 1 chose: " << first_symbol << std::endl;
    std::cout << "Player 2 gets: " << second_symbol << std::endl;

    auto player1 = std::make_shared<bgf::Player<char>>(
        "Player 1", first_symbol, bgf::PlayerType::HUMAN
    );

    auto player2 = std::make_shared<bgf::Player<char>>(
        "Player 2", second_symbol, bgf::PlayerType::HUMAN
    );

    return { player1, player2 };
}

// Get Human Move
std::optional<bgf::Move<char>>
InfinityTicTacToeUI::get_human_move(
    const bgf::Player<char>& player)
{
    int row, col;

    std::cout << player.get_name()
        << " (" << player.get_symbol()
        << "), enter row and column (0-2): ";

    if (!(std::cin >> row >> col))
    {
        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        return std::nullopt;
    }

    return bgf::Move<char>(
        row, col, player.get_symbol()
    );
}
