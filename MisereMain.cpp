#include "MisereTicTacToe.h"

int main() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto players = ui->setup_players();
    auto board = std::make_shared<MisereBoard>();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}