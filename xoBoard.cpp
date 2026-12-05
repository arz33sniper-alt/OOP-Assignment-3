#include "xoBoard.h"

xoBoard::xoBoard()
    : bgf::Board<char>(3, 3, Blank) {
}

bool xoBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != Blank) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool xoBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == Blank) {
        return false;
    }

    board[x][y] = Blank;
    --n_moves;
    return true;
}

bool xoBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool xoBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> xoBoard::clone() const {
    return std::make_unique<xoBoard>(*this);
}

std::vector<bgf::Move<char>> xoBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == Blank) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

std::vector<std::vector<char>> xoBoard::get_display_matrix() const {
    std::vector<std::vector<char>> hidden(rows, std::vector<char>(columns, Blank));

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != Blank) {
                hidden[i][j] = '?';
            }
        }
    }

    return hidden;
}
