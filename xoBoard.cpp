#include " xoBoard.h"
xoBoard :: xoBoard()
: bgf::board<char> (3,3,blank)
{
}
bool xoBoard :: update_board(const bgf :: Move<char>&move)
{
  int x =move.get_x();
  int y = move.get_y();
  char sym = move.get_symbol();

if(!in_ bounds(x,y) || board[x][y] != blank){
return false ;
}

board[x][y] = sym ;
++n_moves; // num of moves added by 1 of 9 
return true ;
}
bool xoBoard :: undo_move ( const bgf :: Move<char>& move)
{
  int x = move.get_x();
  int y = move.get_y();

if (!in_bounds(x,y)|| board[x][y]==blank){ // so we don't erase an empty place
return false ;
}
board [x][y] = blank ;
--n_moves; //go back a step
return true;
}

bool xoBoard :: is_win(const bgf :: Player<char>&player)const {
  char s = player.get_symbol(); // get player sym store it in  s
for (
  
)



