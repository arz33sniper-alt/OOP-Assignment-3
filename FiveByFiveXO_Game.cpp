#include "FiveByFiveXO_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <string>

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

int FiveByFiveBoard::count_three_in_a_row(char s) const {
    int count = 0;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j <= 2; j++) {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) {
                count++;
            }
        }
    }

    for (int j = 0; j < 5; j++) {
        for (int i = 0; i <= 2; i++) {
            if (board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s) {
                count++;
            }
        }
    }

    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 2; j++) {
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s) {
                count++;
            }
        }
    }

    for (int i = 0; i <= 2; i++) {
        for (int j = 2; j < 5; j++) {
            if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s) {
                count++;
            }
        }
    }

    return count;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (n_moves >= 24 || !in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_a_row(me) > count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_a_row(me) < count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_a_row(me) == count_three_in_a_row(opp);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) {
        return moves;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

FiveByFiveAIPlayer::FiveByFiveAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

char FiveByFiveAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveAIPlayer::evaluate(const FiveByFiveBoard& b) const {
    char me = this->symbol;
    char opp = opponent_symbol();

    int score = (b.count_three_in_a_row(me) - b.count_three_in_a_row(opp)) * 10;

    if (b.get_cell(2, 2) == me) {
        score += 2;
    } else if (b.get_cell(2, 2) == opp) {
        score -= 2;
    }

    for (int i = 1; i <= 3; i++) {
        for (int j = 1; j <= 3; j++) {
            if (b.get_cell(i, j) == me) {
                score += 1;
            } else if (b.get_cell(i, j) == opp) {
                score -= 1;
            }
        }
    }

    return score;
}

int FiveByFiveAIPlayer::minimax(FiveByFiveBoard& b, int depth, bool is_max) const {
    if (depth == 0 || b.get_n_moves() >= 24) {
        return evaluate(b);
    }

    if (is_max) {
        int best = std::numeric_limits<int>::min();
        for (const bgf::Move<char>& move : b.get_valid_moves(this->symbol)) {
            b.update_board(move);
            best = std::max(best, minimax(b, depth - 1, false));
            b.undo_move(move);
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const bgf::Move<char>& move : b.get_valid_moves(opponent_symbol())) {
            b.update_board(move);
            best = std::min(best, minimax(b, depth - 1, true));
            b.undo_move(move);
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FiveByFiveAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> sim_base = board->clone();
    FiveByFiveBoard* sim = dynamic_cast<FiveByFiveBoard*>(sim_base.get());
    if (!sim) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> moves = sim->get_valid_moves(this->symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves[0];

    for (const bgf::Move<char>& move : moves) {
        sim->update_board(move);
        int score = minimax(*sim, 2, false);
        sim->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };
    std::string labels[2] = { "Player X", "Player O" };

    for (int i = 0; i < 2; i++) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<FiveByFiveAIPlayer>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
