#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class DiamondBoard : public bgf::Board<char>
{
public:
    static constexpr int SIZE      = 7;         
    static constexpr int MAX_INDEX = SIZE - 1;    
private:
    static constexpr int CENTER = 3;
    static constexpr int PLAYABLE_CELLS = 25;    
    static constexpr char EMPTY   = '.';         
    static constexpr char OUTSIDE = '#';        
    static constexpr int LONG_LINE  = 4;       
    static constexpr int SHORT_LINE = 3;          
    static constexpr std::array<std::array<int, 2>, 4> DIRECTIONS = {
        {
        {{0, 1}}, {{1, 0}}, {{1, 1}}, {{1, -1}}
    }
};
    static bool inside_diamond(int r, int c);
    int longest_run(char symbol, int dr, int dc) const;


public:
    DiamondBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class DiamondConsoleUI : public bgf::ConsoleUI<char>
{
public:
    DiamondConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;
    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
