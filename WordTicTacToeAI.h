#pragma once

#include "BoardGame_Framework.h"
#include "WordTicTacToe.h"

#include <string>
#include <optional>
#include <random>

class WordTicTacToeAI : public bgf::Player<char>
{
public:
    enum Difficulty
    {
        EASY,
        MEDIUM,
        HARD
    };

private:
    Difficulty difficulty;

    std::mt19937 rng{ std::random_device{}() };

public:
    WordTicTacToeAI(
        const std::string& name,
        char symbol,
        Difficulty level
    );

    std::optional<bgf::Move<char>> choose_move() override;
};