#pragma once

#include "BoardGame_Framework.h"

// SUS (3x3): each turn a player places 'S' or 'U' in an empty cell.
// Every S-U-S line completed by a move scores 1 point for whoever made it.
// The game ends when the board is full; the higher score wins.
class SUSGame : public bgf::Board<char>
{
private:
    int scores[2];                       // scores[0] = first player, scores[1] = second

    int countSUSAt(int x, int y) const;  // S-U-S lines passing through (x, y)
    int ownerIndex(const bgf::Player<char>& player) const;

public:
    SUSGame();

    int get_score(int playerIndex) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
