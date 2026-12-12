#pragma once

#include "BoardGame_Framework.h"
#include "WordTicTacToeAI.h"

class WordTicTacToeConsoleUI : public bgf::ConsoleUI<char>
{
public:
    WordTicTacToeConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
