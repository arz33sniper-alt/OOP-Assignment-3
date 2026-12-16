#include "TicTacToe4x4_Game.h"
#include <cmath>
#include <iostream>
#include <limits>

Board4x4::Board4x4()
    : bgf::Board<char>(4, 4, EMPTY_CELL) {
    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}

bool Board4x4::is_ortho_step(int r1, int c1, int r2, int c2) const {
    return (std::abs(r2 - r1) + std::abs(c2 - c1)) == 1;
}

bool Board4x4::three_in_row(char sym) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 3; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym) {
                return true;
            }
        }
    }

    for (int c = 0; c < columns; ++c) {
        for (int r = 0; r <= rows - 3; ++r) {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym) {
                return true;
            }
        }
    }

    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 0; c <= columns - 3; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym) {
                return true;
            }
        }
    }

    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 2; c < columns; ++c) {
            if (board[r][c] == sym && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym) {
                return true;
            }
        }
    }

    return false;
}

bool Board4x4::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    int fx = *move.get_from_x();
    int fy = *move.get_from_y();
    int tx = move.get_x();
    int ty = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) {
        return false;
    }
    if (board[fx][fy] != sym || board[tx][ty] != EMPTY_CELL || !is_ortho_step(fx, fy, tx, ty)) {
        return false;
    }

    board[fx][fy] = EMPTY_CELL;
    board[tx][ty] = sym;
    n_moves++;
    return true;
}

bool Board4x4::is_win(const bgf::Player<char>& player) const {
    return three_in_row(player.get_symbol());
}

bool Board4x4::is_draw(const bgf::Player<char>& player) const {
    return !is_win(player) && get_valid_moves('X').empty() && get_valid_moves('O').empty();
}

std::vector<bgf::Move<char>> Board4x4::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid;
    int dr[4] = { -1, 1, 0, 0 };
    int dc[4] = { 0, 0, -1, 1 };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) {
                continue;
            }
            for (int i = 0; i < 4; ++i) {
                int nr = r + dr[i];
                int nc = c + dc[i];
                if (in_bounds(nr, nc) && board[nr][nc] == EMPTY_CELL) {
                    valid.emplace_back(nr, nc, symbol, r, c);
                }
            }
        }
    }

    return valid;
}

UI4x4::UI4x4()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> UI4x4::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };
    std::string labels[2] = { "Player 1 (X)", "Player 2 (O)" };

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

std::optional<bgf::Move<char>> UI4x4::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, tx, ty;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter from_r from_c to_r to_c (0-3): ";

    while (!(std::cin >> fx >> fy >> tx >> ty)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter 4 numbers (from_r from_c to_r to_c): ";
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}
