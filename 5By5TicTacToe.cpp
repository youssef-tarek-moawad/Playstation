#include "5by5TicTacToe.h"

// Create a 5x5 board filled with empty cells.
FiveByFiveTicTacToe::FiveByFiveTicTacToe()
    : bgf::Board<char>(5, 5, '.') {
}

// Count all possible 3-in-a-row sequences for a symbol.
int FiveByFiveTicTacToe::countThreeInRow(char symbol) const {

    int count = 0;

    // Four possible directions:
    // Horizontal, Vertical, Diagonal down-right, Diagonal down-left.
    const int dx[] = { 0, 1, 1, 1 };
    const int dy[] = { 1, 0, 1, -1 };

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            for (int d = 0; d < 4; d++) {

                int endX = i + 2 * dx[d];
                int endY = j + 2 * dy[d];

                if (!in_bounds(endX, endY))
                    continue;

                if (board[i][j] == symbol &&
                    board[i + dx[d]][j + dy[d]] == symbol &&
                    board[endX][endY] == symbol) {

                    count++;
                }
            }
        }
    }
   

    return count;
}
// Place a player's mark in an empty cell.
int FiveByFiveTicTacToe::get_score(char symbol) const
{
    return countThreeInRow(symbol);
}

// Place a player's mark in an empty cell.
bool FiveByFiveTicTacToe::update_board(
    const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != '.')
        return false;

    if (n_moves >= 24)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

// Check whether the player has the highest score after 24 moves.
bool FiveByFiveTicTacToe::is_win(
    const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    int playerScore = countThreeInRow(player.get_symbol());

    char opponentSymbol =
        (player.get_symbol() == 'X') ? 'O' : 'X';

    int opponentScore = countThreeInRow(opponentSymbol);

    return playerScore > opponentScore;
}

// Check whether the player has a lower score after 24 moves.
bool FiveByFiveTicTacToe::is_lose(
    const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    int playerScore = countThreeInRow(player.get_symbol());

    char opponentSymbol =
        (player.get_symbol() == 'X') ? 'O' : 'X';

    int opponentScore = countThreeInRow(opponentSymbol);

    return playerScore < opponentScore;
}

// The game is a draw when both players have equal scores.
bool FiveByFiveTicTacToe::is_draw(
    const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    int playerScore = countThreeInRow(player.get_symbol());

    char opponentSymbol =
        (player.get_symbol() == 'X') ? 'O' : 'X';

    int opponentScore = countThreeInRow(opponentSymbol);

    return playerScore == opponentScore;
}

// Undo a previous move. Used by Smart AI.
bool FiveByFiveTicTacToe::undo_move(
    const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = '.';
    n_moves--;

    return true;
}

// Create an independent copy of the current board.
std::unique_ptr<bgf::Board<char>>
FiveByFiveTicTacToe::clone() const {

    return std::make_unique<FiveByFiveTicTacToe>(*this);
}

// Return all currently empty cells as valid moves.

std::vector<bgf::Move<char>>
FiveByFiveTicTacToe::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            if (board[i][j] == '.') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}