#include "FourInRow_Game.h"
#include <iostream>
#include <limits>

FourInRowBoard::FourInRowBoard() : bgf::Board<char>(6, 7, BLANK) {}

bool FourInRowBoard::update_board(const bgf::Move<char>& move) {
    int c = move.get_y();
    char s = move.get_symbol();

    if (c < 0 || c >= columns || (s != 'X' && s != 'O'))
        return false;

    for (int r = rows - 1; r >= 0; --r)
        if (board[r][c] == BLANK) {
            board[r][c] = s;
            ++n_moves;
            return true;
        }

    return false;
}

bool FourInRowBoard::is_win(const bgf::Player<char>& p) const {
    const int dr[] = {0, 1, 1, 1};
    const int dc[] = {1, 0, 1, -1};
    char s = p.get_symbol();

    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == s)
                for (int d = 0; d < 4; ++d) {
                    int er = r + 3 * dr[d], ec = c + 3 * dc[d];
                    if (!in_bounds(er, ec)) continue;

                    bool four = true;
                    for (int k = 1; k < 4; ++k)
                        if (board[r + k * dr[d]][c + k * dc[d]] != s)
                            four = false;

                    if (four) return true;
                }

    return false;
}

bool FourInRowBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == rows * columns;
}

std::vector<bgf::Move<char>> FourInRowBoard::get_valid_moves(char s) const {
    std::vector<bgf::Move<char>> moves;

    for (int c = 0; c < columns; ++c)
        if (board[0][c] == BLANK)
            moves.emplace_back(0, c, s);

    return moves;
}

FourInRowSmartPlayer::FourInRowSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> FourInRowSmartPlayer::choose_move() {
    const auto* b = dynamic_cast<const FourInRowBoard*>(get_board_ptr());
    auto moves = b ? b->get_valid_moves(symbol) : std::vector<bgf::Move<char>>{};
    if (moves.empty()) return std::nullopt;

    char opp_sym = (symbol == 'X') ? 'O' : 'X';
    bgf::Player<char> opp("Opp", opp_sym, bgf::PlayerType::HUMAN);
    std::optional<bgf::Move<char>> block;

    for (const auto& m : moves) {
        FourInRowBoard s1 = *b, s2 = *b;
        s1.update_board(m);
        if (s1.is_win(*this)) return m;
        s2.update_board(bgf::Move<char>(0, m.get_y(), opp_sym));
        if (s2.is_win(opp)) block = m;
    }
    return block ? block : moves[moves.size() / 2];
}

FourInRowConsoleUI::FourInRowConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInRowConsoleUI::setup_players() {
    auto make_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<FourInRowSmartPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {make_player("Player X", 'X'), make_player("Player O", 'O')};
}

std::optional<bgf::Move<char>>
FourInRowConsoleUI::get_human_move(const bgf::Player<char>& p) {
    int c;
    std::cout << p.get_name() << " (" << p.get_symbol()
              << "), choose a column (0 to 6): ";

    while (!(std::cin >> c) || c < 0 || c > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter a column from 0 to 6: ";
    }

    return bgf::Move<char>(0, c, p.get_symbol());
}
