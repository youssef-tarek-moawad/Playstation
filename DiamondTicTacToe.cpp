#include "DiamondTicTacToe.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

bool DiamondBoard::inside_diamond(int r, int c)
{
    return r >= 0 && r < SIZE && c >= 0 && c < SIZE &&
           std::abs(r - CENTER) + std::abs(c - CENTER) <= CENTER;
}

// A 7x7 grid: every cell starts as OUTSIDE, then the diamond cells become EMPTY.
DiamondBoard::DiamondBoard()
    : bgf::Board<char>(SIZE, SIZE, OUTSIDE)
{
    for (int r = 0; r < SIZE; ++r)
    {
        for (int c = 0; c < SIZE; ++c)
        {
            if (inside_diamond(r, c))
                board[r][c] = EMPTY;
        }
    }
}

int DiamondBoard::longest_run(char symbol, int dr, int dc) const
{
    int best = 0;

    for (int r = 0; r < SIZE; ++r)
    {
        for (int c = 0; c < SIZE; ++c)
        {
            if (board[r][c] != symbol)
                continue;
            int pr = r - dr;
            int pc = c - dc;
            if (inside_diamond(pr, pc) && board[pr][pc] == symbol)
                continue;

            int length = 0;
            int cr = r;
            int cc = c;
            while (inside_diamond(cr, cc) && board[cr][cc] == symbol)
            {
                ++length;
                cr += dr;
                cc += dc;
            }
            best = std::max(best, length);
        }
    }
    return best;
}

// A move is legal only if the cell is inside the diamond and still empty.
bool DiamondBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!inside_diamond(x, y) || board[x][y] != EMPTY)
        return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    if (!inside_diamond(x, y) || board[x][y] != move.get_symbol())
        return false;

    board[x][y] = EMPTY;
    --n_moves;
    return true;
}
bool DiamondBoard::is_win(const bgf::Player<char>& player) const
{
    const char symbol = player.get_symbol();
    std::array<int, 4> longest{};
    for (std::size_t d = 0; d < DIRECTIONS.size(); ++d)
        longest[d] = longest_run(symbol, DIRECTIONS[d][0], DIRECTIONS[d][1]);

    for (std::size_t long_dir = 0; long_dir < longest.size(); ++long_dir)
    {
        if (longest[long_dir] < LONG_LINE)
            continue;

        for (std::size_t short_dir = 0; short_dir < longest.size(); ++short_dir)
        {
            if (short_dir != long_dir && longest[short_dir] >= SHORT_LINE)
                return true;
        }
    }
    return false;
}
bool DiamondBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == PLAYABLE_CELLS && !is_win(player);
}
std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}
std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int r = 0; r < SIZE; ++r)
    {
        for (int c = 0; c < SIZE; ++c)
        {
            if (inside_diamond(r, c) && board[r][c] == EMPTY)
                moves.emplace_back(r, c, symbol);
        }
    }
    return moves;
}
DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3)
{

}
std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::AI:
            std::cout << "Smart AI is not available for Diamond yet. "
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
std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x = 0;
    int y = 0;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to " << DiamondBoard::MAX_INDEX << "): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > DiamondBoard::MAX_INDEX ||
           y < 0 || y > DiamondBoard::MAX_INDEX)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and "
                  << DiamondBoard::MAX_INDEX << ": ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
