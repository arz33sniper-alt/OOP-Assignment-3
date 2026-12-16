#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "InfinityXO_Game.h"
#include "xoBoard.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "MemoryXO_UI.h"
#include "FiveByFiveXO_Game.h"
#include "WordXO_Game.h"
#include "pyramid_tic_tac_toe.h"
#include "tic_tac_toe_4*4.h"
#include "SUS_Game.h"
#include "FourInRow_Game.h"
#include <iostream>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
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

void play_memory_xo() {
    auto ui = std::make_shared<MemoryXOConsoleUI>();
    auto board = std::make_shared<xoBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five_xo() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    std::cout << "Final Score -> X: " << board->count_three_in_a_row('X')
              << " | O: " << board->count_three_in_a_row('O') << "\n";
}

void play_word_xo() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void tic_tac_toe_4*4() {
    auto ui = std::make_shared<tic_tac_toe_4*4ConsoleUI>();
    auto board = std::make_shared<tic_tac_toe_4*4Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void pyramid_tic_tac_toe() {
    auto ui = std::make_shared<pyramid_tic_tac_toeConsoleUI>();
    auto board = std::make_shared<pyramid_tic_tac_toeBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_row() {
    auto ui = std::make_shared<FourInRowConsoleUI>();
    auto board = std::make_shared<FourInRowBoard>();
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
            << "3. Memory Tic-Tac-Toe (3x3)\n"
            << "4. 5x5 Tic-Tac-Toe\n"
            << "5. Word Tic-Tac-Toe (3x3)\n"
            << "6.pyramid_tic_tac_toe\n"
            << "7.tic_tac_toe_4*4\n"
            << "8. SUS (3x3)\n"
            << "9. Four-in-a-row (6x7)\n"
            << "10. Misere Tic-Tac-Toe (3x3)\n"
            << "11. Diamond Tic-Tac-Toe (5x5)\n"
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
            play_memory_xo();
            break;
        case 4:
            play_five_by_five_xo();
            break;
        case 5:
            play_word_xo();
            break;
         case 6:
           pyramid_tic_tac_toe();
            break;
        case 7:
           tic_tac_toe_4*4();
            break;
        case 8:
            play_sus();
            break;
        case 9:
            play_four_in_row();
            break;
        case 10:
            play_misere();
            break;
        case 11:
            play_diamond();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
