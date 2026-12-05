#include "InfinityXO_Game.h"
#include <iostream>
#include <limits>

InfinityXOBoard::InfinityXOBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    move_history.push({ x, y });
    n_moves++;

    if (move_history.size() > 6) {
        std::pair<int, int> oldest = move_history.front();
        move_history.pop();
        board[oldest.first][oldest.second] = BLANK;
    }

    return true;
}

bool InfinityXOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) {
            return true;
        }
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) {
            return true;
        }
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) {
        return true;
    }
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {
        return true;
    }

    return false;
}

bool InfinityXOBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

std::vector<bgf::Move<char>> InfinityXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

InfinityXOConsoleUI::InfinityXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityXOConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };
    std::string labels[2] = { "Player X", "Player O" };

    for (int i = 0; i < 2; i++) {
        std::string name = prompt_player_name(labels[i]);

        std::cout << "Choose " << labels[i] << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n> ";

        int choice = 1;
        while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> InfinityXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
