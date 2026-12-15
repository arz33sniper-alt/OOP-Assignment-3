#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "InfinityXO_Game.h"
#include <iostream>
#include "xoBoard.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<xoBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity_xo() {
    auto ui = std::make_shared<InfinityXOConsoleUI>();
    auto board = std::make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Infinity Tic-Tac-Toe (3x3)\n"
            << "3. Misere Tic-Tac-Toe (3x3)\n"
            << "4. Diamond Tic-Tac-Toe (5x5)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_infinity_xo();
            break;
        case 3:
            play_misere();
            break;
        case 4:
            play_diamond(); 
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
