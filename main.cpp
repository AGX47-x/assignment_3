#include "BoardGame_Framework.h"
#include "infinity_XO.h"
#include "memory_XO.h"
#include "MisereTicTacToe.h"
#include "DiamondTicTacToe.h"
#include "FourByFourXO.h"
#include "PyramidXO.h"
#include "FiveByFiveTicTacToe.h"
#include "WordTicTacToe.h"
#include "NumericalTicTacToe.h"
#include "SUS_XO.h"
#include "ConnectFour.h"
#include <iostream>
#include <limits>
#include <memory>

using namespace std;

void play_infinityXO()
{
    auto ui = make_shared<infinityUI>();
    auto board = make_shared<infinityXO>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memoryXO()
{
    auto ui = make_shared<memoryUI>();
    auto board = make_shared<memoryXO>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misereXO()
{
    auto ui = make_shared<MisereUI>();
    auto board = make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamondXO()
{
    auto ui = make_shared<DiamondUI>();
    auto board = make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_fourByFourXO()
{
    auto ui = make_shared<FourByFourUI>();
    auto board = make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramidXO()
{
    auto ui = make_shared<PyramidUI>();
    auto board = make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_fiveByFiveXO()
{
    auto ui = make_shared<FiveByFiveConsoleUI>();
    auto board = make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_wordXO()
{
    auto ui = make_shared<WordConsoleUI>();
    auto board = make_shared<WordBoard>("dic.txt");
    if (!board->has_dictionary())
    {
        cout << "Warning: dic.txt was not loaded or is empty.\n";
    }
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numericalXO()
{
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_susXO()
{
    auto ui = make_shared<SUSConsoleUI>();
    auto board = make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    cout << "Final SUS count -> "
         << players[0]->get_name() << ": " << board->get_p1_sus()
         << " | "
         << players[1]->get_name() << ": " << board->get_p2_sus() << "\n";
}

void play_connectFour()
{
    auto ui = make_shared<ConnectFourUI>();
    auto board = make_shared<ConnectFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main()
{
    while (true)
    {
        cout << "\n==============================\n"
             << "            X-O's\n"
             << "==============================\n"
             << "1. Infinity X-O (3x3)\n"
             << "2. Memory X-O (3x3)\n"
             << "3. Misere X-O (3x3)\n"
             << "4. Diamond X-O (5x5)\n"
             << "5. 4x4 X-O (4x4)\n"
             << "6. Pyramid X-O (3x5)\n"
             << "7. 5x5 X-O (5x5)\n"
             << "8. Word X-O (3x3)\n"
             << "9. Numerical X-O (3x3)\n"
             << "10. SUS (3x3)\n"
             << "11. Connect Four (6x7)\n"
             << "0. Exit\n"
             << "Choose a game: ";

        int choice;
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
            play_infinityXO();
            break;
        case 2:
            play_memoryXO();
            break;
        case 3:
            play_misereXO();
            break;
        case 4:
            play_diamondXO();
            break;
        case 5:
            play_fourByFourXO();
            break;
        case 6:
            play_pyramidXO();
            break;
        case 7:
            play_fiveByFiveXO();
            break;
        case 8:
            play_wordXO();
            break;
        case 9:
            play_numericalXO();
            break;
        case 10:
            play_susXO();
            break;
        case 11:
            play_connectFour();
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}