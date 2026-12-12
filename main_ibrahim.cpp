#include "SUS_UI.h"
#include "FourInARow_UI.h"

int main()
{
    std::cout << "1. SUS\n2. Four-in-a-row\n> ";
    int choice = 1;
    std::cin >> choice;

    if (choice == 1) {
        auto ui = std::make_shared<SUS_UI>();
        auto board = std::make_shared<SUSGame>();
        bgf::GameEngine<char> engine(board, ui->setup_players(), ui);
        engine.run();
    }
    else {
        auto ui = std::make_shared<FourInARow_UI>();
        auto board = std::make_shared<FourInARowGame>();
        bgf::GameEngine<char> engine(board, ui->setup_players(), ui);
        engine.run();
    }
    return 0;
}
