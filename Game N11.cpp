#include "InfinityTicTacToe.h"
#include <memory>

int main()
{
    // Create the console interface
    auto ui = std::make_shared<InfinityTicTacToeUI>();

    // Create the two players
    auto players = ui->setup_players();

    // Create the game board using Player 1's symbol
    auto board = std::make_shared<InfinityTicTacToeBoard>(
        players[0]->get_symbol()
    );

    // Create the game engine
    bgf::GameEngine<char> game(board, players, ui);

    // Start the game
    game.run();

    return 0;
}