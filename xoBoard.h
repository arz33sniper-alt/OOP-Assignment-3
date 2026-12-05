#ifndef xo_BOARD_H
#define xo_BOARD_H

\#include "BoardGame_Framework.h"
#include <vector>
#include <memory>


class xoBoard : public bgf ::Board<char> {
private:
static constexpr char Blank =' ' ;

public:
xoBoard ();
bool update_board(const bgf::Move<char>& move) override;
bool undo_move(const bgf :: Move<char> & move) override;
bool is_win(const bgf :: Player<char>& move) override;
bool is_draw(const bgf :: Player<char>& move) override;
std:: uniqe_ptr<bgf::board<char>> clone() const override ;
std:: vector <bgf ::Move<char>> get_valid_moves (char symbol) const override;
};
#enfif



