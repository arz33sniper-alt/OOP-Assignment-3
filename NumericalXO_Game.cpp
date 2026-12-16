#include "NumericalXO_Game.h"
#include <iostream>
#include <iomanip>
#include <limits>

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, 0) {
    for (int i = 0; i < 10; i++) {
        used[i] = false;
    }
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int val = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0) {
        return false;
    }
    if (val < 1 || val > 9 || used[val]) {
        return false;
    }

    bool odd_turn = (n_moves % 2 == 0);
    if (odd_turn && val % 2 == 0) {
        return false;
    }
    if (!odd_turn && val % 2 != 0) {
        return false;
    }

    board[x][y] = val;
    used[val] = true;
    n_moves++;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15) {
            return true;
        }
        if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0 &&
            board[0][i] + board[1][i] + board[2][i] == 15) {
            return true;
        }
    }

    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }

    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }

    return false;
}

bool NumericalBoard::is_lose(const bgf::Player<int>&) const {
    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    bool need_odd = (symbol % 2 != 0);

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] == 0) {
                for (int v = 1; v <= 9; v++) {
                    if (!used[v] && ((v % 2 != 0) == need_odd)) {
                        moves.emplace_back(r, c, v);
                    }
                }
            }
        }
    }
    return moves;
}

NumericalUI::NumericalUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;
    int symbols[2] = { 1, 2 };
    std::string labels[2] = { "Player 1 (Odd: 1,3,5,7,9)", "Player 2 (Even: 2,4,6,8)" };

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
            players[i] = std::make_shared<bgf::RandomPlayer<int>>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<int>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, val;
    bool is_odd = (player.get_symbol() % 2 != 0);

    std::cout << "\n" << player.get_name()
              << (is_odd ? " (Odd: 1,3,5,7,9)" : " (Even: 2,4,6,8)")
              << ", enter x y and number: ";

    while (!(std::cin >> x >> y >> val)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and number: ";
    }

    return bgf::Move<int>(x, y, val);
}

void NumericalUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < cols; j++) {
        std::cout << std::setw(cell_width + 1) << j;
    }
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; i++) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] == 0) {
                std::cout << std::setw(cell_width) << " " << " |";
            } else {
                std::cout << std::setw(cell_width) << matrix[i][j] << " |";
            }
        }
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
    std::cout << std::endl;
}
