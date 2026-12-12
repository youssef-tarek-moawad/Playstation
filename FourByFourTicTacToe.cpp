#include "FourByFourTicTacToe.h"
#include <array>
#include <cstdlib> // Provides std::abs(int) reliably across all compilers

FourByFourTicTacToe::FourByFourTicTacToe(char first_symbol)
    : bgf::Board<char>(4, 4, '.'), next_symbol(first_symbol) {
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool FourByFourTicTacToe::update_board(const bgf::Move<char>& move) {
    const auto origin = move.get_origin();
    if (!origin) return false;

    const int r1 = origin->first;
    const int c1 = origin->second;
    const int r2 = move.get_x();
    const int c2 = move.get_y();
    const char sym = move.get_symbol();

    // Validate turn order, bounds, ownership, empty destination, and 1-step orthogonal slide
    if (sym != next_symbol) return false;
    if (!in_bounds(r1, c1) || !in_bounds(r2, c2)) return false;
    if (board[r1][c1] != sym || board[r2][c2] != blank_symbol) return false;
    if (std::abs(r1 - r2) + std::abs(c1 - c2) != 1) return false;

    // Execute slide
    board[r1][c1] = blank_symbol;
    board[r2][c2] = sym;
    ++n_moves;
    next_symbol = (next_symbol == 'X') ? 'O' : 'X';

    return true;
}

bool FourByFourTicTacToe::is_win(const bgf::Player<char>& player) const {
    const char sym = player.get_symbol();

    // Horizontal & vertical 3-in-a-row checks
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j <= 1; ++j) {
            if (board[i][j] == sym && board[i][j + 1] == sym && board[i][j + 2] == sym)
                return true;
            if (board[j][i] == sym && board[j + 1][i] == sym && board[j + 2][i] == sym)
                return true;
        }
    }

    // Main and off-center 3-in-a-row diagonal checks
    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym)
                return true;
            if (board[r][c + 2] == sym && board[r + 1][c + 1] == sym && board[r + 2][c] == sym)
                return true;
        }
    }

    return false;
}

bool FourByFourTicTacToe::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    return n_moves >= 100 || get_valid_moves(next_symbol).empty();
}

bool FourByFourTicTacToe::undo_move(const bgf::Move<char>& move) {
    const auto origin = move.get_origin();
    if (!origin) return false;

    const int r1 = origin->first;
    const int c1 = origin->second;
    const int r2 = move.get_x();
    const int c2 = move.get_y();
    const char sym = move.get_symbol();

    if (!in_bounds(r1, c1) || !in_bounds(r2, c2)) return false;
    if (board[r2][c2] != sym || board[r1][c1] != blank_symbol) return false;

    board[r2][c2] = blank_symbol;
    board[r1][c1] = sym;
    --n_moves;
    next_symbol = sym;

    return true;
}

std::unique_ptr<bgf::Board<char>> FourByFourTicTacToe::clone() const {
    return std::make_unique<FourByFourTicTacToe>(*this);
}

std::vector<bgf::Move<char>> FourByFourTicTacToe::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(16); // At most 4 tokens * 4 directions

    constexpr std::array<std::pair<int, int>, 4> dirs{{{ -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }}};

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] != symbol) continue;

            for (const auto& [dr, dc] : dirs) {
                const int nr = r + dr;
                const int nc = c + dc;
                if (in_bounds(nr, nc) && board[nr][nc] == blank_symbol) {
                    moves.emplace_back(nr, nc, symbol, r, c);
                }
            }
        }
    }
    return moves;
}