#pragma once

#include "BoardGame_Framework.h"
#include <string>
#include <unordered_set>
#include <vector>

class WordTicTacToe : public bgf::Board<char>
{
private:
    std::unordered_set<std::string> dictionary;
    char lastMoveOwner;

    void loadDictionary(const std::string& filename);
    bool isValidWord(const std::string& word) const;
    bool hasValidWord() const;

public:
    WordTicTacToe();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    char get_letter(int row, int col) const;
    bool is_valid_word(const std::string& word) const;
};