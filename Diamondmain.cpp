#include "DiamondTicTacToe.h"
#include <memory>

int main()
{
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto players = ui->setup_players();
    auto board = std::make_shared<DiamondBoard>();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    return 0;
}
