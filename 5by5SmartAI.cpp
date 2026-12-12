#include "5by5SmartAI.h"

#include <limits>
#include <algorithm>

using namespace std;

FiveByFiveSmartAI::FiveByFiveSmartAI(
    string name,
    char symbol,
    AIDifficulty difficulty)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
    difficulty(difficulty)
{
}


// Evaluate the board
int FiveByFiveSmartAI::evaluateBoard(
    const bgf::Board<char>& currentBoard) const
{
    const auto& grid = currentBoard.get_board_matrix();

    char aiSymbol = this->symbol;
    char opponentSymbol = (aiSymbol == 'X') ? 'O' : 'X';

    int score = 0;

    const int dx[] = { 0, 1, 1, 1 };
    const int dy[] = { 1, 0, 1, -1 };

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            for (int d = 0; d < 4; d++)
            {
                int endX = i + 2 * dx[d];
                int endY = j + 2 * dy[d];

                if (endX < 0 || endX >= 5 ||
                    endY < 0 || endY >= 5)
                    continue;

                int aiCount = 0;
                int opponentCount = 0;

                for (int k = 0; k < 3; k++)
                {
                    char cell = grid[i + k * dx[d]][j + k * dy[d]];

                    if (cell == aiSymbol)
                        aiCount++;
                    else if (cell == opponentSymbol)
                        opponentCount++;
                }

                if (aiCount > 0 && opponentCount > 0)
                    continue;

                if (aiCount == 3)
                    score += 100;
                else if (aiCount == 2)
                    score += 8;
                else if (aiCount == 1)
                    score += 1;

                if (opponentCount == 3)
                    score -= 100;
                else if (opponentCount == 2)
                    score -= 8;
                else if (opponentCount == 1)
                    score -= 1;
            }
        }
    }

    return score;
}


// Minimax algorithm
int FiveByFiveSmartAI::minimax(
    bgf::Board<char>& currentBoard,
    int depth,
    bool maximizingPlayer,
    char aiSymbol,
    char opponentSymbol)
{
    if (depth == 0 || currentBoard.get_n_moves() >= 24)
        return evaluateBoard(currentBoard);

    char currentSymbol = maximizingPlayer
        ? aiSymbol
        : opponentSymbol;

    auto moves = currentBoard.get_valid_moves(currentSymbol);

    if (moves.empty())
        return evaluateBoard(currentBoard);

    if (maximizingPlayer)
    {
        int bestScore = numeric_limits<int>::lowest();

        for (const auto& move : moves)
        {
            auto simulatedBoard = currentBoard.clone();

            if (!simulatedBoard ||
                !simulatedBoard->update_board(move))
                continue;

            int score = minimax(
                *simulatedBoard,
                depth - 1,
                false,
                aiSymbol,
                opponentSymbol
            );

            bestScore = max(bestScore, score);
        }

        return bestScore;
    }
    else
    {
        int bestScore = numeric_limits<int>::max();

        for (const auto& move : moves)
        {
            auto simulatedBoard = currentBoard.clone();

            if (!simulatedBoard ||
                !simulatedBoard->update_board(move))
                continue;

            int score = minimax(
                *simulatedBoard,
                depth - 1,
                true,
                aiSymbol,
                opponentSymbol
            );

            bestScore = min(bestScore, score);
        }

        return bestScore;
    }
}


// Choose the best move
optional<bgf::Move<char>> FiveByFiveSmartAI::choose_move()
{
    const bgf::Board<char>* currentBoard = this->get_board_ptr();

    if (!currentBoard)
        return nullopt;

    auto moves = currentBoard->get_valid_moves(this->symbol);

    if (moves.empty())
        return nullopt;


    // EASY: Choose a random move
    if (difficulty == AIDifficulty::EASY)
    {
        uniform_int_distribution<int> dist(
            0, static_cast<int>(moves.size()) - 1
        );

        return moves[dist(rng)];
    }


    // MEDIUM: Choose the move with the best immediate score
    // HARD: Use Minimax to consider the opponent's response

    char aiSymbol = this->symbol;
    char opponentSymbol = (aiSymbol == 'X') ? 'O' : 'X';

    int bestScore = numeric_limits<int>::lowest();

    vector<bgf::Move<char>> bestMoves;

    for (const auto& move : moves)
    {
        auto simulatedBoard = currentBoard->clone();

        if (!simulatedBoard ||
            !simulatedBoard->update_board(move))
            continue;

        int score;

        if (difficulty == AIDifficulty::MEDIUM)
        {
            score = evaluateBoard(*simulatedBoard);
        }
        else
        {
            score = minimax(
                *simulatedBoard,
                2,
                false,
                aiSymbol,
                opponentSymbol
            );
        }

        if (score > bestScore)
        {
            bestScore = score;
            bestMoves.clear();
            bestMoves.push_back(move);
        }
        else if (score == bestScore)
        {
            bestMoves.push_back(move);
        }
    }

    if (bestMoves.empty())
        return nullopt;

    uniform_int_distribution<int> dist(
        0, static_cast<int>(bestMoves.size()) - 1
    );

    return bestMoves[dist(rng)];
}