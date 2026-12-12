#include "FourInARow.h"

static const int ROWS = 6;
static const int COLS = 7;

FourInARowGame::FourInARowGame()
    : bgf::Board<char>(ROWS, COLS, '.') {
}

char FourInARowGame::opponentOf(char symbol) {
    return (symbol == 'X') ? 'O' : 'X';
}

bool FourInARowGame::isFull() const {
    return n_moves == ROWS * COLS;
}

// Scans the whole board, so it stays correct after undo_move.
bool FourInARowGame::hasFour(char symbol) const {
    const int dx[] = { 0, 1, 1, 1 };
    const int dy[] = { 1, 0, 1, -1 };

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] != symbol) continue;
            for (int d = 0; d < 4; d++) {
                int ex = i + 3 * dx[d], ey = j + 3 * dy[d];
                if (!in_bounds(ex, ey)) continue;
                if (board[i + dx[d]][j + dy[d]] == symbol &&
                    board[i + 2 * dx[d]][j + 2 * dy[d]] == symbol &&
                    board[ex][ey] == symbol)
                    return true;
            }
        }
    }
    return false;
}

// Only the column (get_y) matters; the row is found by gravity.
bool FourInARowGame::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (col < 0 || col >= COLS) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    if (board[0][col] != '.') return false;       // column full

    int row = ROWS - 1;
    while (board[row][col] != '.') row--;

    board[row][col] = symbol;
    n_moves++;
    return true;
}

bool FourInARowGame::is_win(const bgf::Player<char>& player) const {
    return hasFour(player.get_symbol());
}

bool FourInARowGame::is_lose(const bgf::Player<char>& player) const {
    return hasFour(opponentOf(player.get_symbol()));
}

bool FourInARowGame::is_draw(const bgf::Player<char>&) const {
    return isFull() && !hasFour('X') && !hasFour('O');
}

// Removes the top piece of the move's column (used by the Smart AI).
bool FourInARowGame::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= COLS) return false;

    int row = 0;
    while (row < ROWS && board[row][col] == '.') row++;
    if (row == ROWS) return false;                 // empty column
    if (board[row][col] != move.get_symbol()) return false;

    board[row][col] = '.';
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> FourInARowGame::clone() const {
    return std::make_unique<FourInARowGame>(*this);
}

// One move per non-full column; x is the row the piece would land on.
std::vector<bgf::Move<char>> FourInARowGame::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int j = 0; j < COLS; j++) {
        if (board[0][j] != '.') continue;
        int row = ROWS - 1;
        while (board[row][j] != '.') row--;
        moves.emplace_back(row, j, symbol);
    }
    return moves;
}
