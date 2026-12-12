#include "WordTicTacToeAI.h"

#include <vector>
#include <algorithm>
#include <utility>
#include <optional>

using namespace std;


// Check whether a move completes a valid word.
// The previous move is simulated without changing the real board.
static bool formsWord(
    const WordTicTacToe& game,
    int row,
    int col,
    char letter,
    int previousRow = -1,
    int previousCol = -1,
    char previousLetter = '\0'
)
{
    const int dx[] = { 0, 1, 1, 1 };
    const int dy[] = { 1, 0, 1, -1 };

    auto cellAt = [&](int r, int c) -> char
        {
            if (r == row && c == col)
                return letter;

            if (r == previousRow && c == previousCol)
                return previousLetter;

            return game.get_letter(r, c);
        };

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            for (int d = 0; d < 4; d++)
            {
                int endX = i + 2 * dx[d];
                int endY = j + 2 * dy[d];

                if (endX < 0 || endX >= 3 ||
                    endY < 0 || endY >= 3)
                    continue;

                bool containsMove = false;
                string word;

                for (int k = 0; k < 3; k++)
                {
                    int r = i + k * dx[d];
                    int c = j + k * dy[d];

                    if (r == row && c == col)
                        containsMove = true;

                    word += cellAt(r, c);
                }

                if (!containsMove)
                    continue;

                if (word.find('.') != string::npos)
                    continue;

                string reversedWord = word;
                reverse(reversedWord.begin(), reversedWord.end());

                if (game.is_valid_word(word) ||
                    game.is_valid_word(reversedWord))
                    return true;
            }
        }
    }

    return false;
}


// Constructor
WordTicTacToeAI::WordTicTacToeAI(
    const string& name,
    char symbol,
    Difficulty level
)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
    difficulty(level)
{
}


// Choose a move
optional<bgf::Move<char>> WordTicTacToeAI::choose_move()
{
    const WordTicTacToe* game =
        dynamic_cast<const WordTicTacToe*>(this->get_board_ptr());

    if (!game)
        return nullopt;

    vector<bgf::Move<char>> moves =
        game->get_valid_moves(this->get_symbol());

    if (moves.empty())
        return nullopt;

    uniform_int_distribution<int> randomMove(
        0, static_cast<int>(moves.size()) - 1
    );


    // First: Check if AI can win immediately.
    vector<bgf::Move<char>> winningMoves;

    for (const auto& move : moves)
    {
        if (formsWord(
            *game,
            move.get_x(),
            move.get_y(),
            move.get_symbol()
        ))
        {
            winningMoves.push_back(move);
        }
    }

    if (!winningMoves.empty())
    {
        uniform_int_distribution<int> dist(
            0, static_cast<int>(winningMoves.size()) - 1
        );

        return winningMoves[dist(rng)];
    }


    // EASY: Choose any random valid move.
    if (difficulty == EASY)
    {
        return moves[randomMove(rng)];
    }


    // MEDIUM: Try to occupy a cell where the opponent
    // could complete a word on the next turn.
    if (difficulty == MEDIUM)
    {
        vector<pair<int, int>> threatCells;

        for (int row = 0; row < 3; row++)
        {
            for (int col = 0; col < 3; col++)
            {
                if (game->get_letter(row, col) != '.')
                    continue;

                bool isThreat = false;

                for (char letter = 'A'; letter <= 'Z'; letter++)
                {
                    if (formsWord(*game, row, col, letter))
                    {
                        isThreat = true;
                        break;
                    }
                }

                if (isThreat)
                    threatCells.emplace_back(row, col);
            }
        }

        if (!threatCells.empty())
        {
            uniform_int_distribution<int> cellDist(
                0, static_cast<int>(threatCells.size()) - 1
            );

            auto cell = threatCells[cellDist(rng)];

            uniform_int_distribution<int> letterDist(0, 25);

            char letter = static_cast<char>('A' + letterDist(rng));

            return bgf::Move<char>(
                cell.first,
                cell.second,
                letter
            );
        }

        return moves[randomMove(rng)];
    }


    // HARD: Choose the move that leaves the opponent
    // with the fewest immediate winning cells.

    int bestScore = 1000;
    vector<bgf::Move<char>> bestMoves;

    for (const auto& candidate : moves)
    {
        int replyThreats = 0;

        for (int row = 0; row < 3; row++)
        {
            for (int col = 0; col < 3; col++)
            {
                if (game->get_letter(row, col) != '.')
                    continue;

                if (row == candidate.get_x() &&
                    col == candidate.get_y())
                    continue;

                bool canWin = false;

                for (char letter = 'A'; letter <= 'Z'; letter++)
                {
                    if (formsWord(
                        *game,
                        row,
                        col,
                        letter,
                        candidate.get_x(),
                        candidate.get_y(),
                        candidate.get_symbol()
                    ))
                    {
                        canWin = true;
                        break;
                    }
                }

                if (canWin)
                    replyThreats++;
            }
        }

        if (replyThreats < bestScore)
        {
            bestScore = replyThreats;
            bestMoves.clear();
            bestMoves.push_back(candidate);
        }
        else if (replyThreats == bestScore)
        {
            bestMoves.push_back(candidate);
        }
    }

    if (bestMoves.empty())
        return nullopt;

    uniform_int_distribution<int> bestDist(
        0, static_cast<int>(bestMoves.size()) - 1
    );

    return bestMoves[bestDist(rng)];
}