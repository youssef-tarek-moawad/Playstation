#pragma once

#include <algorithm>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "BoardGame_Framework.h"

template <typename T>
class SmartAIPlayer : public bgf::Player<T> {
private:
    T opponent_symbol;
    int max_depth;

    // Evaluates the board state from the AI's perspective
    int evaluate(const bgf::Board<T>& board, int depth) const {
        if (board.is_win(*this)) {
            return 100 - depth; // Prefer faster wins
        }

        // Temporary player object representing the opponent to check opponent win
        bgf::Player<T> opponent("Opponent", opponent_symbol, bgf::PlayerType::HUMAN);
        if (board.is_win(opponent)) {
            return -100 + depth; // Delay losses if unavoidable
        }

        return 0;
    }

    int minimax(bgf::Board<T>& board, int depth, int alpha, int beta, bool is_maximizing) const {
        const int score = evaluate(board, depth);
        if (score != 0 || depth >= max_depth) {
            return score;
        }

        const T current_sym = is_maximizing ? this->symbol : opponent_symbol;
        const std::vector<bgf::Move<T>> valid_moves = board.get_valid_moves(current_sym);

        if (valid_moves.empty()) {
            return 0; // Draw / Stalemate
        }

        if (is_maximizing) {
            int best = std::numeric_limits<int>::min();
            for (const auto& move : valid_moves) {
                board.update_board(move);
                best = std::max(best, minimax(board, depth + 1, alpha, beta, false));
                board.undo_move(move);

                alpha = std::max(alpha, best);
                if (beta <= alpha) break; // Alpha-Beta cutoff
            }
            return best;
        } else {
            int best = std::numeric_limits<int>::max();
            for (const auto& move : valid_moves) {
                board.update_board(move);
                best = std::min(best, minimax(board, depth + 1, alpha, beta, true));
                board.undo_move(move);

                beta = std::min(beta, best);
                if (beta <= alpha) break; // Alpha-Beta cutoff
            }
            return best;
        }
    }

public:
    SmartAIPlayer(std::string name, T symbol, T opponent_sym, int depth = 6)
        : bgf::Player<T>(std::move(name), symbol, bgf::PlayerType::AI),
          opponent_symbol(opponent_sym),
          max_depth(depth) {}

    std::optional<bgf::Move<T>> choose_move() override {
        const bgf::Board<T>* original_board = this->get_board_ptr();
        if (!original_board) return std::nullopt;

        // Clone the board so Minimax never mutates the real game board
        std::unique_ptr<bgf::Board<T>> sim_board = original_board->clone();
        if (!sim_board) return std::nullopt;

        std::vector<bgf::Move<T>> valid_moves = sim_board->get_valid_moves(this->symbol);
        if (valid_moves.empty()) return std::nullopt;

        int best_val = std::numeric_limits<int>::min();
        bgf::Move<T> best_move = valid_moves[0];

        int alpha = std::numeric_limits<int>::min();
        const int beta = std::numeric_limits<int>::max();

        for (const auto& move : valid_moves) {
            sim_board->update_board(move);
            int move_val = minimax(*sim_board, 1, alpha, beta, false);
            sim_board->undo_move(move);

            if (move_val > best_val) {
                best_val = move_val;
                best_move = move;
            }
            alpha = std::max(alpha, best_val);
        }

        return best_move;
    }
};
/*
### How to Use It in Your `UI::setup_players()`

When `prompt_player_type` returns `bgf::PlayerType::AI`, instantiate `SmartAIPlayer<char>` like this:

```cpp
// Example inside your ConsoleUI<char>::setup_players():
// For Pyramid Tic-Tac-Toe, depth = 9 plays perfectly.
// For 4x4 Tic-Tac-Toe, depth = 5 or 6 is fast and strong.
auto ai_player = std::make_shared<SmartAIPlayer<char>>("Smart Bot", 'O', 'X', 6);

```
*/