#pragma once

#include "BoardGame_Framework.h"
#include <cstdlib>
#include "SUS.h"
#include <cctype>

// Smart AI for SUS: for each candidate move it simulates the move on a clone,
// then assumes the opponent replies with their best scoring move, and picks the
// move with the best (my gain - opponent's best reply gain). Ties are random.
class SUSSmartPlayer : public bgf::Player<char>
{
private:
    std::mt19937 rng{ std::random_device{}() };

    static int diff(const SUSGame& g, int me) {
        return g.get_score(me) - g.get_score(1 - me);
    }

public:
    SUSSmartPlayer(const std::string& name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<char>> choose_move() override {
        const bgf::Board<char>* board = get_board_ptr();
        if (!board) return std::nullopt;

        std::vector<bgf::Move<char>> moves = board->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        int me = (symbol == 'X' || symbol == 'S') ? 0 : 1;   // same rule as SUSGame
        int bestValue = -1000;
        std::vector<bgf::Move<char>> best;

        for (const auto& m : moves) {
            auto c1 = board->clone();
            SUSGame* g1 = static_cast<SUSGame*>(c1.get());
            int before = diff(*g1, me);
            g1->update_board(m);
            int myGain = diff(*g1, me) - before;

            // Opponent's best reply: the one that lowers my advantage the most.
            int worstReply = 0;
            int afterMine = diff(*g1, me);
            for (const auto& r : g1->get_valid_moves(symbol)) {
                auto c2 = g1->clone();
                SUSGame* g2 = static_cast<SUSGame*>(c2.get());
                g2->update_board(r);
                int oppGain = afterMine - diff(*g2, me);
                if (oppGain > worstReply) worstReply = oppGain;
            }

            int value = myGain - worstReply;
            if (value > bestValue) { bestValue = value; best.clear(); }
            if (value == bestValue) best.push_back(m);
        }

        std::uniform_int_distribution<int> dist(0, static_cast<int>(best.size()) - 1);
        return best[dist(rng)];
    }
};

class SUS_UI : public bgf::ConsoleUI<char>
{
public:
    SUS_UI() : bgf::ConsoleUI<char>(1) {}

    // Player symbols 'X' / 'O' only identify the players (first / second).
    // The letter placed on the board (S or U) is chosen at every move.
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        const char ids[2] = { 'X', 'O' };
        const char* labels[2] = { "Player 1", "Player 2" };

        for (int i = 0; i < 2; i++) {
            std::string name = prompt_player_name(labels[i]);
            bgf::PlayerType type = prompt_player_type(labels[i]);

            if (type == bgf::PlayerType::RANDOM)
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, ids[i]);
            else if (type == bgf::PlayerType::AI)
                players[i] = std::make_shared<SUSSmartPlayer>(name, ids[i]);
            else
                players[i] = std::make_shared<bgf::Player<char>>(name, ids[i], bgf::PlayerType::HUMAN);
        }
        return players;
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int x, y;
        char letter;
        std::cout << player.get_name() << " - enter row, column and letter (S or U), e.g. 1 2 S: ";
        if (!(std::cin >> x >> y >> letter)) {
            if (std::cin.eof()) std::exit(0);   // input closed: stop instead of looping forever
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
        return bgf::Move<char>(x, y, letter);
    }
};
