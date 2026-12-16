#include "SUS_Game.h"
#include <iostream>
#include <limits>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK) {}

int SUSBoard::count_sus() const {
    const int dr[] = {0, 1, 1, 1};
    const int dc[] = {1, 0, 1, -1};
    int total = 0;

    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            for (int d = 0; d < 4; ++d) {
                int er = r + 2 * dr[d], ec = c + 2 * dc[d];
                if (in_bounds(er, ec) &&
                    board[r][c] == 'S' &&
                    board[r + dr[d]][c + dc[d]] == 'U' &&
                    board[er][ec] == 'S')
                    ++total;
            }

    return total;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != BLANK || (s != 'S' && s != 'U'))
        return false;

    int before = count_sus();
    board[r][c] = s;
    ++n_moves;

    if (s == 'S') s_score += count_sus() - before;
    else u_score += count_sus() - before;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& p) const {
    return n_moves == 9 &&
        (p.get_symbol() == 'S' ? s_score > u_score : u_score > s_score);
}

bool SUSBoard::is_lose(const bgf::Player<char>& p) const {
    return n_moves == 9 &&
        (p.get_symbol() == 'S' ? s_score < u_score : u_score < s_score);
}

bool SUSBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && s_score == u_score;
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char s) const {
    std::vector<bgf::Move<char>> moves;

    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == BLANK)
                moves.emplace_back(r, c, s);

    return moves;
}

SUSSmartPlayer::SUSSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> SUSSmartPlayer::choose_move() {
    const auto* b = dynamic_cast<const SUSBoard*>(get_board_ptr());
    auto moves = b ? b->get_valid_moves(symbol) : std::vector<bgf::Move<char>>{};
    if (moves.empty()) return std::nullopt;

    char opp = (symbol == 'S') ? 'U' : 'S';
    int my_old = (symbol == 'S') ? b->s_score : b->u_score;
    int opp_old = (opp == 'S') ? b->s_score : b->u_score;
    std::optional<bgf::Move<char>> block;

    for (const auto& m : moves) {
        SUSBoard s1 = *b, s2 = *b;
        s1.update_board(m);
        if (((symbol == 'S') ? s1.s_score : s1.u_score) > my_old) return m;
        s2.update_board(bgf::Move<char>(m.get_x(), m.get_y(), opp));
        if (((opp == 'S') ? s2.s_score : s2.u_score) > opp_old) block = m;
    }
    return block ? block : moves[moves.size() / 2];
}

SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto make_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<SUSSmartPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {make_player("Player S", 'S'), make_player("Player U", 'U')};
}

std::optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(const bgf::Player<char>& p) {
    int r, c;
    std::cout << p.get_name() << " (" << p.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(std::cin >> r >> c) || r < 0 || r > 2 || c < 0 || c > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter two numbers from 0 to 2: ";
    }

    return bgf::Move<char>(r, c, p.get_symbol());
}
