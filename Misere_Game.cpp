#include "Misere_Game.h"



MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (s != 'X' && s != 'O') return false;
    board[x][y] = s;
    ++n_moves;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool MisereBoard::has_three(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true; // row
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true; // column
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    return false;
}

.
bool MisereBoard::is_win(const bgf::Player<char>&) const { return false; }
bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}


bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
    return moves;
}


MisereMinimaxPlayer::MisereMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char MisereMinimaxPlayer::opponent_symbol() const { return symbol == 'X' ? 'O' : 'X'; }

int MisereMinimaxPlayer::negamax(bgf::Board<char>& sim, char to_move, char other, int depth) const {
    bgf::Player<char> mover("sim", to_move, bgf::PlayerType::AI);
    auto moves = sim.get_valid_moves(to_move);
    if (moves.empty()) return 0;

    int best = -1000;
    for (const auto& m : moves) {
        sim.update_board(m);
        int score;
        if (sim.is_lose(mover)) score = -(100 - depth);
        else if (sim.get_valid_moves(other).empty()) score = 0;
        else score = -negamax(sim, other, to_move, depth + 1);
        sim.undo_move(m);
        if (score > best) best = score;
    }
    return best;
}

std::optional<bgf::Move<char>> MisereMinimaxPlayer::choose_move() {
    const bgf::Board<char>* real = get_board_ptr();
    if (!real) return std::nullopt;

    auto sim = real->clone();
    auto moves = sim->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    bgf::Player<char> me("sim", symbol, bgf::PlayerType::AI);
    char other = opponent_symbol();

    int best = -1000;
    std::optional<bgf::Move<char>> best_move;
    for (const auto& m : moves) {
        sim->update_board(m);
        int score;
        if (sim->is_lose(me)) score = -100;
        else if (sim->get_valid_moves(other).empty()) score = 0;
        else score = -negamax(*sim, other, symbol, 1);
        sim->undo_move(m);
        if (score > best) { best = score; best_move = m; }
    }
    return best_move;
}



MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };
    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<MisereMinimaxPlayer>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-2): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
