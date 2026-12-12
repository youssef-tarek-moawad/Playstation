#include "SUS.h"

static const int SIZE = 3;

SUSGame::SUSGame()
    : bgf::Board<char>(SIZE, SIZE, '.') {
    scores[0] = scores[1] = 0;
}

int SUSGame::countSUSAt(int x, int y) const {
    const int dx[] = { 0, 1, 1, 1 };
    const int dy[] = { 1, 0, 1, -1 };
    int count = 0;

    for (int d = 0; d < 4; d++) {
        if (board[x][y] == 'S') {
            for (int s = -1; s <= 1; s += 2) {
                int mx = x + s * dx[d], my = y + s * dy[d];
                int ex = x + 2 * s * dx[d], ey = y + 2 * s * dy[d];
                if (in_bounds(ex, ey) && board[mx][my] == 'U' && board[ex][ey] == 'S')
                    count++;
            }
        }
        else if (board[x][y] == 'U') {
            int ax = x - dx[d], ay = y - dy[d];
            int bx = x + dx[d], by = y + dy[d];
            if (in_bounds(ax, ay) && in_bounds(bx, by) &&
                board[ax][ay] == 'S' && board[bx][by] == 'S')
                count++;
        }
    }
    return count;
}

int SUSGame::ownerIndex(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    return (s == 'X' || s == 'S') ? 0 : 1;
}

int SUSGame::get_score(int playerIndex) const {
    return scores[playerIndex];
}

bool SUSGame::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != '.') return false;
    if (symbol != 'S' && symbol != 'U') return false;

    int mover = n_moves % 2;         
    board[x][y] = symbol;
    n_moves++;
    scores[mover] += countSUSAt(x, y);
    return true;
}

bool SUSGame::is_win(const bgf::Player<char>& player) const {
    if (n_moves != SIZE * SIZE) return false;
    int me = ownerIndex(player);
    return scores[me] > scores[1 - me];
}

bool SUSGame::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != SIZE * SIZE) return false;
    int me = ownerIndex(player);
    return scores[me] < scores[1 - me];
}

bool SUSGame::is_draw(const bgf::Player<char>& player) const {
    if (n_moves != SIZE * SIZE) return false;
    int me = ownerIndex(player);
    return scores[me] == scores[1 - me];
}

bool SUSGame::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != move.get_symbol()) return false;
    if (n_moves == 0) return false;

    int mover = (n_moves - 1) % 2;
    scores[mover] -= countSUSAt(x, y);
    board[x][y] = '.';
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> SUSGame::clone() const {
    return std::make_unique<SUSGame>(*this);
}

std::vector<bgf::Move<char>> SUSGame::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == '.') {
                moves.emplace_back(i, j, 'S');
                moves.emplace_back(i, j, 'U');
            }
    return moves;
}
