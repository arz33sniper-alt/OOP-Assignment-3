#include "PyramidXO_Game.h"
#include <iostream>
#include <limits>

bool PyramidBoard::valid_cell(int r, int c) const {
    if (r == 0) return c == 2;
    if (r == 1) return c >= 1 && c <= 3;
    if (r == 2) return c >= 0 && c <= 4;
    return false;
}

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLOCKED) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (valid_cell(r, c)) {
                board[r][c] = BLANK;
            }
        }
    }
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!valid_cell(r, c) || board[r][c] != BLANK) {
        return false;
    }

    board[r][c] = sym;
    n_moves++;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    const int win_lines[7][3][2] = {
        { {0, 2}, {1, 1}, {2, 0} },
        { {0, 2}, {1, 3}, {2, 4} },
        { {0, 2}, {1, 2}, {2, 2} },
        { {1, 1}, {1, 2}, {1, 3} },
        { {2, 0}, {2, 1}, {2, 2} },
        { {2, 1}, {2, 2}, {2, 3} },
        { {2, 2}, {2, 3}, {2, 4} }
    };

    for (int i = 0; i < 7; ++i) {
        if (board[win_lines[i][0][0]][win_lines[i][0][1]] == s &&
            board[win_lines[i][1][0]][win_lines[i][1][1]] == s &&
            board[win_lines[i][2][0]][win_lines[i][2][1]] == s) {
            return true;
        }
    }

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= 9 && !is_win(player);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (valid_cell(r, c) && board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }

    return moves;
}

PyramidUI::PyramidUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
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

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row (0-2) and col (0-4): ";

    while (!(std::cin >> r >> c) || r < 0 || r > 2 || c < 0 || c > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2) and col (0-4): ";
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}
