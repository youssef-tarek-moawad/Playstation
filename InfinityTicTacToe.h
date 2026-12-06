#pragma once

#include "BoardGame_Framework.h"
#include <deque>
#include <utility>

class InfinityTicTacToeBoard : public bgf::Board<char>
{
private:
    std::deque<std::pair<int, int>> x_moves;
    std::deque<std::pair<int, int>> o_moves;
    char next_symbol = 'X';

public:
    InfinityTicTacToeBoard(char first_symbol);

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;
};

class InfinityTicTacToeUI : public bgf::ConsoleUI<char>
{
public:
    InfinityTicTacToeUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
