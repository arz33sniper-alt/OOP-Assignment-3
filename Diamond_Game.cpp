#include "Diamond_Game.h"
#include <algorithm>

namespace {

struct Window {
    int length;
    int direction;
    std::array<std::pair<int, int>, 4> cells;
};

const int DR[4] = { 0, 1, 1, 1 };
const int DC[4] = { 1, 0, 1, -1 };

const std::vector<Window>& windows() {
    static const std::vector<Window> all = [] {
        std::vector<Window> result;
        for (int r = 0; r < 5; ++r)
            for (int c = 0; c < 5; ++c)
                for (int d = 0; d < 4; ++d)
                    for (int len = 3; len <= 4; ++len) {
                        Window w{};
                        w.length = len;
                        w.direction = d;
                        bool ok = true;
                        for (int k = 0; k < len && ok; ++k) {
                            int rr = r + k * DR[d];
                            int cc = c + k * DC[d];
                            if (!DiamondBoard::is_playable(rr, cc)) ok = false;
                            else w.cells[k] = { rr, cc };
                        }
                        if (ok) result.push_back(w);
                    }
        return result;
    }();
    return all;
}

int evaluate(const bgf::Board<char>& b, char me, char other) {
    int score = 0;
    for (const auto& w : windows()) {
        int mine = 0, theirs = 0;
        for (int k = 0; k < w.length; ++k) {
            char v = b.get_cell(w.cells[k].first, w.cells[k].second);
            if (v == me) ++mine;
            else if (v == other) ++theirs;
        }
        int weight = (w.length == 4) ? 3 : 2;
        if (theirs == 0) score += weight * mine * mine;
        if (mine == 0) score -= weight * theirs * theirs;
    }
    return score;
}

}

DiamondBoard::DiamondBoard() : bgf::Board<char>(SIZE, SIZE, BLANK) {}

bool DiamondBoard::is_playable(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (s != 'X' && s != 'O') return false;
    board[x][y] = s;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || (board[x][y] != 'X' && board[x][y] != 'O')) return false;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    bool three[4] = { false, false, false, false };
    bool four[4] = { false, false, false, false };

    for (const auto& w : windows()) {
        bool all = true;
        for (int k = 0; k < w.length; ++k) {
            if (board[w.cells[k].first][w.cells[k].second] != s) {
                all = false;
                break;
            }
        }
        if (all) {
            if (w.length == 3) three[w.direction] = true;
            else four[w.direction] = true;
        }
    }

    for (int a = 0; a < 4; ++a)
        for (int b = 0; b < 4; ++b)
            if (a != b && three[a] && four[b]) return true;
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == TOTAL_CELLS && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
    return moves;
}

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char DiamondMinimaxPlayer::opponent_symbol() const { return symbol == 'X' ? 'O' : 'X'; }

int DiamondMinimaxPlayer::search(bgf::Board<char>& sim, const bgf::Player<char>& mover,
                                 const bgf::Player<char>& other, int depth, int alpha, int beta) const {
    auto moves = sim.get_valid_moves(mover.get_symbol());
    if (moves.empty()) return 0;

    int best = -100000;
    for (const auto& m : moves) {
        sim.update_board(m);
        int score;
        if (sim.is_win(mover)) score = 10000 + depth;
        else if (sim.get_valid_moves(other.get_symbol()).empty()) score = 0;
        else if (depth == 0) score = evaluate(sim, mover.get_symbol(), other.get_symbol());
        else score = -search(sim, other, mover, depth - 1, -beta, -alpha);
        sim.undo_move(m);

        best = std::max(best, score);
        alpha = std::max(alpha, score);
        if (alpha >= beta) break;
    }
    return best;
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* real = get_board_ptr();
    if (!real) return std::nullopt;

    auto sim = real->clone();
    auto moves = sim->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    bgf::Player<char> me("me", symbol, bgf::PlayerType::AI);
    bgf::Player<char> other("other", opponent_symbol(), bgf::PlayerType::AI);

    int best = -100000;
    std::optional<bgf::Move<char>> best_move;
    for (const auto& m : moves) {
        sim->update_board(m);
        int score;
        if (sim->is_win(me)) score = 100000;
        else if (sim->get_valid_moves(other.get_symbol()).empty()) score = 0;
        else score = -search(*sim, other, me, SEARCH_DEPTH, -100000, 100000);
        sim->undo_move(m);

        if (score > best) {
            best = score;
            best_move = m;
        }
        if (score >= 100000) break;
    }
    return best_move;
}

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };
    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<DiamondMinimaxPlayer>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-4): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
