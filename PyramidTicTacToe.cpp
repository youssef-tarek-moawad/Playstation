#include "PyramidTicTacToe.h"

bool PyramidTicTacToe::is_pyramid_cell(int r, int c) const {
    if (!in_bounds(r, c)) return false;
    if (r == 0) return c == 2;
    if (r == 1) return c >= 1 && c <= 3;
    if (r == 2) return c >= 0 && c <= 4;
    return false;
}

PyramidTicTacToe::PyramidTicTacToe(char first_symbol)
    : bgf::Board<char>(3, 5, blocked_symbol), next_symbol(first_symbol) {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (is_pyramid_cell(r, c)) {
                board[r][c] = blank_symbol;
            }
        }
    }
}

bool PyramidTicTacToe::update_board(const bgf::Move<char>& move) {
    const int r = move.get_x();
    const int c = move.get_y();
    const char sym = move.get_symbol();

    if (move.has_origin()) return false;
    if (sym != next_symbol) return false;
    if (!is_pyramid_cell(r, c)) return false;
    if (board[r][c] != blank_symbol) return false;

    board[r][c] = sym;
    ++n_moves;
    next_symbol = (next_symbol == 'X') ? 'O' : 'X';

    return true;
}

bool PyramidTicTacToe::is_win(const bgf::Player<char>& player) const {
    const char sym = player.get_symbol();

    if (board[0][2] == sym && board[1][2] == sym && board[2][2] == sym) {
        return true;
    }

    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
        return true;
    }
    if (board[0][2] == sym && board[1][3] == sym && board[2][4] == sym) {
        return true;
    }

    if (board[1][1] == sym && board[1][2] == sym && board[1][3] == sym) {
        return true;
    }

    for (int c = 0; c <= 2; ++c) {
        if (board[2][c] == sym && board[2][c + 1] == sym && board[2][c + 2] == sym) {
            return true;
        }
    }

    return false;
}

bool PyramidTicTacToe::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    return n_moves >= 9;
}

bool PyramidTicTacToe::undo_move(const bgf::Move<char>& move) {
    const int r = move.get_x();
    const int c = move.get_y();
    const char sym = move.get_symbol();

    if (!is_pyramid_cell(r, c)) return false;
    if (board[r][c] != sym) return false;

    board[r][c] = blank_symbol;
    --n_moves;
    next_symbol = sym;

    return true;
}

std::unique_ptr<bgf::Board<char>> PyramidTicTacToe::clone() const {
    return std::make_unique<PyramidTicTacToe>(*this);
}

std::vector<bgf::Move<char>> PyramidTicTacToe::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9);

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (is_pyramid_cell(r, c) && board[r][c] == blank_symbol) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}