#include "MemoryTicTacToe.h"
#include <iostream>
#include <limits>
#include <string>

MemoryBoard::MemoryBoard()
    : bgf::Board<char>(SIZE, SIZE, BLANK)
{
}
bool MemoryBoard::has_line(char symbol) const
{
    for (int i = 0; i < SIZE; ++i)
    {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
            return true;
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)
            return true;
    }
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
        return true;
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
        return true;

    return false;
}
bool MemoryBoard::game_finished() const
{
    return has_line('X') ||
           has_line('O') ||
           n_moves == SIZE * SIZE;
}

bool MemoryBoard::update_board(const bgf::Move<char>& move)
{
    if (game_finished())
        return false;

    int x = move.get_x();
    int y = move.get_y();

    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || board[x][y] != BLANK)
        return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}
bool MemoryBoard::is_win(const bgf::Player<char>& player) const
{
    return has_line(player.get_symbol());
}
bool MemoryBoard::is_draw(const bgf::Player<char>&) const
{
    return n_moves == SIZE * SIZE &&
           !has_line('X') &&
           !has_line('O');
}
std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < SIZE; ++i)
    {
        for (int j = 0; j < SIZE; ++j)
        {
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
        }
    }
    return moves;
}
std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const
{
    std::vector<std::vector<char>> shown = board;

    if (game_finished())
        return shown;          

    for (int i = 0; i < SIZE; ++i)
    {
        for (int j = 0; j < SIZE; ++j)
        {
            if (shown[i][j] != BLANK)
                shown[i][j] = HIDDEN;
        }
    }
    return shown;
}
MemoryConsoleUI::MemoryConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::AI:
            std::cout << "Smart AI is not available for Memory Tic-Tac-Toe. "
                         "Using a Random Computer for " << name << ".\n";
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}
std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x = 0;
    int y = 0;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to " << MemoryBoard::MAX_INDEX << "): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > MemoryBoard::MAX_INDEX ||
           y < 0 || y > MemoryBoard::MAX_INDEX)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and "
                  << MemoryBoard::MAX_INDEX << ": ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
