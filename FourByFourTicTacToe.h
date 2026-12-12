#pragma once

#include <memory>
#include <vector>
#include "BoardGame_Framework.h"

class FourByFourTicTacToe : public bgf::Board<char> {
private:
    char next_symbol;
    const char blank_symbol = '.';

public:
    explicit FourByFourTicTacToe(char first_symbol = 'X');

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};