#include "MemoryTicTacToe.h"
#include <memory>

int main() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto players = ui->setup_players();
    auto board = std::make_shared<MemoryBoard>();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}