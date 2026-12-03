#include "BoardGame_Framework.h"
#include "infinity_XO.h"
#include <iostream>
void play_infinityXO()
{
    auto ui = std::make_shared<infinityUI>();
    auto board = std::make_shared<infinityXO>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << "            X-O's\n"
                  << "==============================\n"
                  << "1. infinity X-0 (3x3)\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
            play_infinityXO();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}