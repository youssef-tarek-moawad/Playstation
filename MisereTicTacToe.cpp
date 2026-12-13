#include "MisereTicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

// ============================================================
//  MisereBoard
// ============================================================

// A 3x3 board whose empty cells hold BLANK.
MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK)
{
}

// Does this symbol own a complete row, column or diagonal?
bool MisereBoard::has_line(char symbol) const
{
    // Rows and columns
    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
            return true;
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)
            return true;
    }

    // The two diagonals
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
        return true;
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
        return true;

    return false;
}

// Place a mark if the cell exists and is empty.
bool MisereBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

// Remove a mark (used by the AI while it searches).
bool MisereBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// In Misere nobody wins by completing a line, so this is always false.
bool MisereBoard::is_win(const bgf::Player<char>&) const
{
    return false;
}

// Completing a line is a loss. The engine then announces the opponent as winner.
bool MisereBoard::is_lose(const bgf::Player<char>& player) const
{
    return has_line(player.get_symbol());
}

// Draw = board is full AND this player did not complete a line.
// (If the 9th move completes a line, it is a loss, not a draw.)
bool MisereBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == rows * columns && !is_lose(player);
}

// A copy of the current board, so the AI can try moves without touching the real game.
std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const
{
    return std::make_unique<MisereBoard>(*this);
}

// Every empty cell is a legal move.
std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
        }
    }
    return moves;
}

// ============================================================
//  MisereMinimaxPlayer (Smart AI)
// ============================================================

MisereMinimaxPlayer::MisereMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

char MisereMinimaxPlayer::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

// Scores a position from the AI's point of view.
//   +(10 - depth): the opponent was forced to complete a line (good, the sooner the better)
//   -(10 - depth): the AI completed a line (bad, the later the better)
//   0            : draw
int MisereMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const
{
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // In Misere, completing a line means losing.
    if (sim_board.is_lose(self_probe)) return depth - 10;
    if (sim_board.is_lose(opp_probe))  return 10 - depth;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing)
    {
        // AI's turn: choose the move with the highest score.
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol))
        {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else
    {
        // Opponent's turn: assume he picks the move with the lowest score for the AI.
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

// Try every legal move on a private copy of the board and keep the best one.
std::optional<bgf::Move<char>> MisereMinimaxPlayer::choose_move()
{
    const bgf::Board<char>* real_board = this->get_board_ptr();
    if (!real_board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = real_board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates)
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);   // next turn belongs to the opponent
        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

// ============================================================
//  MisereConsoleUI
// ============================================================

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

// Ask for name and type of each player, then build the matching object.
std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<MisereMinimaxPlayer>(name, symbol);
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

// Read a row and a column (0..2). Keeps asking until both are valid numbers.
// Whether the cell is empty is checked by MisereBoard::update_board.
std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
