#include "WordXO_Game.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary("dic.txt");
}

void WordBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    std::string word;
    while (file >> word) {
        for (char& ch : word) {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }
        if (word.size() == 3) {
            dictionary.insert(word);
        }
    }
}

bool WordBoard::is_valid_word(char a, char b, char c) const {
    if (a == BLANK || b == BLANK || c == BLANK) {
        return false;
    }
    std::string forward = { a, b, c };
    std::string backward = { c, b, a };
    return dictionary.count(forward) > 0 || dictionary.count(backward) > 0;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char ch = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(static_cast<unsigned char>(ch))) {
        return false;
    }

    board[x][y] = ch;
    n_moves++;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    for (int i = 0; i < 3; i++) {
        if (is_valid_word(board[i][0], board[i][1], board[i][2])) {
            return true;
        }
        if (is_valid_word(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    if (is_valid_word(board[0][0], board[1][1], board[2][2])) {
        return true;
    }
    if (is_valid_word(board[0][2], board[1][1], board[2][0])) {
        return true;
    }

    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                for (char ch = 'A'; ch <= 'Z'; ch++) {
                    moves.push_back(bgf::Move<char>(i, j, ch));
                }
            }
        }
    }

    return moves;
}

WordAIPlayer::WordAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> WordAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    std::vector<bgf::Move<char>> moves = sim->get_valid_moves(this->symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    for (const bgf::Move<char>& move : moves) {
        sim->update_board(move);
        if (sim->is_win(*this)) {
            return move;
        }
        sim->undo_move(move);
    }

    bgf::Player<char> opp("Opponent", 'O', bgf::PlayerType::HUMAN);
    std::optional<bgf::Move<char>> safe_move = std::nullopt;

    for (const bgf::Move<char>& move : moves) {
        sim->update_board(move);

        bool opp_can_win = false;
        if (sim->get_n_moves() >= 2) {
            std::vector<bgf::Move<char>> opp_moves = sim->get_valid_moves('O');
            for (const bgf::Move<char>& reply : opp_moves) {
                sim->update_board(reply);
                if (sim->is_win(opp)) {
                    opp_can_win = true;
                }
                sim->undo_move(reply);
                if (opp_can_win) {
                    break;
                }
            }
        }

        sim->undo_move(move);

        if (!opp_can_win) {
            if (move.get_x() == 1 && move.get_y() == 1) {
                return move;
            }
            if (!safe_move.has_value()) {
                safe_move = move;
            }
        }
    }

    if (safe_move.has_value()) {
        return safe_move;
    }
    return moves[0];
}

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { '1', '2' };
    std::string labels[2] = { "Player 1", "Player 2" };

    for (int i = 0; i < 2; i++) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<WordAIPlayer>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << ", enter x, y (0 to 2) and a letter (A-Z): ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 ||
           !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x y (0-2) and a letter (A-Z): ";
    }

    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(x, y, letter);
}
