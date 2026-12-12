#pragma once

#include "BoardGame_Framework.h"
#include "5by5TicTacToe.h"

#include <random>

enum class AIDifficulty
{
    EASY,
    MEDIUM,
    HARD
};

class FiveByFiveSmartAI : public bgf::Player<char>
{
private:
    AIDifficulty difficulty;

    std::mt19937 rng{ std::random_device{}() };

    int evaluateBoard(const bgf::Board<char>& board) const;

    int minimax(
        bgf::Board<char>& board,
        int depth,
        bool maximizingPlayer,
        char aiSymbol,
        char opponentSymbol
    );

public:
    FiveByFiveSmartAI(
        std::string name,
        char symbol,
        AIDifficulty difficulty
    );

    std::optional<bgf::Move<char>> choose_move() override;
};