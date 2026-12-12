#pragma once

#include "BoardGame_Framework.h"

// Four-in-a-row (6 rows x 7 columns). A move chooses a column (move.get_y());
// the symbol falls to the lowest empty cell. Four in a line wins.
class FourInARowGame : public bgf::Board<char>
{
private:
    bool hasFour(char symbol) const;
    bool isFull() const;
    static char opponentOf(char symbol);

public:
    FourInARowGame();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
