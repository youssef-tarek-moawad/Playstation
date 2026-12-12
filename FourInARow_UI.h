#pragma once

#include "BoardGame_Framework.h"
#include <cstdlib>
#include "FourInARow.h"
#include <algorithm>

// Smart AI for Four-in-a-row: negamax search with alpha-beta pruning (depth 5).
// Leaf positions are scored by looking at every window of 4 cells.
class FourInARowSmartPlayer : public bgf::Player<char>
{
private:
    static const int DEPTH = 5;
    static const int WIN_SCORE = 100000;

    static char other(char s) { return (s == 'X') ? 'O' : 'X'; }

    // Score of one window of 4 cells from the point of view of `me`.
    static int scoreWindow(int mine, int theirs, int empty) {
        if (mine > 0 && theirs > 0) return 0;          // blocked for both
        if (mine == 3 && empty == 1) return 5;
        if (mine == 2 && empty == 2) return 2;
        if (theirs == 3 && empty == 1) return -6;      // opponent threat
        if (theirs == 2 && empty == 2) return -2;
        return 0;
    }

    static int evaluate(const std::vector<std::vector<char>>& b, char me) {
        const int R = static_cast<int>(b.size());
        const int C = static_cast<int>(b[0].size());
        const int dx[] = { 0, 1, 1, 1 };
        const int dy[] = { 1, 0, 1, -1 };
        char opp = other(me);
        int total = 0;

        for (int i = 0; i < R; i++)
            if (b[i][C / 2] == me) total += 3;           // centre column is strongest
            else if (b[i][C / 2] == opp) total -= 3;

        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++)
                for (int d = 0; d < 4; d++) {
                    int ex = i + 3 * dx[d], ey = j + 3 * dy[d];
                    if (ex < 0 || ex >= R || ey < 0 || ey >= C) continue;
                    int mine = 0, theirs = 0, empty = 0;
                    for (int k = 0; k < 4; k++) {
                        char c = b[i + k * dx[d]][j + k * dy[d]];
                        if (c == me) mine++;
                        else if (c == opp) theirs++;
                        else empty++;
                    }
                    total += scoreWindow(mine, theirs, empty);
                }
        return total;
    }

    // Value of the position for `cur` (the side to move).
    int negamax(FourInARowGame& g, int depth, int alpha, int beta, char cur) const {
        bgf::Player<char> prevPlayer("", other(cur), bgf::PlayerType::HUMAN);
        if (g.is_win(prevPlayer)) return -(WIN_SCORE + depth);   // opponent already connected 4
        std::vector<bgf::Move<char>> moves = g.get_valid_moves(cur);
        if (moves.empty()) return 0;                              // full board
        if (depth == 0) return evaluate(g.get_board_matrix(), cur);

        // Try centre columns first: better pruning.
        std::sort(moves.begin(), moves.end(), [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
            return std::abs(a.get_y() - 3) < std::abs(b.get_y() - 3);
        });

        int best = -std::numeric_limits<int>::max();
        for (const auto& m : moves) {
            g.update_board(m);
            int v = -negamax(g, depth - 1, -beta, -alpha, other(cur));
            g.undo_move(m);
            if (v > best) best = v;
            if (best > alpha) alpha = best;
            if (alpha >= beta) break;
        }
        return best;
    }

public:
    FourInARowSmartPlayer(const std::string& name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<char>> choose_move() override {
        const bgf::Board<char>* board = get_board_ptr();
        if (!board) return std::nullopt;

        std::vector<bgf::Move<char>> moves = board->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        std::sort(moves.begin(), moves.end(), [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
            return std::abs(a.get_y() - 3) < std::abs(b.get_y() - 3);
        });

        auto copy = board->clone();
        FourInARowGame* g = static_cast<FourInARowGame*>(copy.get());

        int bestValue = -std::numeric_limits<int>::max();
        bgf::Move<char> bestMove = moves[0];
        for (const auto& m : moves) {
            g->update_board(m);
            int v = -negamax(*g, DEPTH - 1, -std::numeric_limits<int>::max(),
                             std::numeric_limits<int>::max(), other(symbol));
            g->undo_move(m);
            if (v > bestValue) { bestValue = v; bestMove = m; }
        }
        return bestMove;
    }
};

class FourInARow_UI : public bgf::ConsoleUI<char>
{
public:
    FourInARow_UI() : bgf::ConsoleUI<char>(1) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        const char symbols[2] = { 'X', 'O' };
        const char* labels[2] = { "Player 1 (X)", "Player 2 (O)" };

        for (int i = 0; i < 2; i++) {
            std::string name = prompt_player_name(labels[i]);
            bgf::PlayerType type = prompt_player_type(labels[i]);

            if (type == bgf::PlayerType::RANDOM)
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
            else if (type == bgf::PlayerType::AI)
                players[i] = std::make_shared<FourInARowSmartPlayer>(name, symbols[i]);
            else
                players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
        return players;
    }

    // The player only picks a column; the board drops the piece.
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int col;
        std::cout << player.get_name() << " - choose a column (0-6): ";
        if (!(std::cin >> col)) {
            if (std::cin.eof()) std::exit(0);   // input closed: stop instead of looping forever
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(0, col, player.get_symbol());
    }
};
