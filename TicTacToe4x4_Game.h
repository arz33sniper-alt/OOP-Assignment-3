#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class Board4x4 : public bgf::Board<char> {
private:
    static constexpr char EMPTY_CELL = ' ';
    bool is_ortho_step(int r1, int c1, int r2, int c2) const;
    bool three_in_row(char sym) const;

public:
    Board4x4();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class UI4x4 : public bgf::ConsoleUI<char> {
public:
    UI4x4();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
