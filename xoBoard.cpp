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

for (int i=0 ; i<3;++i){
if (board [i][0]==s&& board[i][1]==s&&borad[i][2]==s) ||
  (board[0][i]==s&& board[1][i]==s&& board[2][i]==s)) {// check row and coulmn
return true;
}
}
 return (board[0][0] ==s&& board [1][1] ==s && board [2][2]==s) ||
   (board[0][2] ==s&& board[1][1] ==s&& board [2][0] ==s );// check diagonal
}

bool xoBoard :: is_draw(const bgf::Player<char>& player )const {
  return n_moves == 9&& !is_win(player);
}
std::uniqe_ptr<bgf::board<char>> xoBoard::clone() const{
  return std::make_uniqe<xoBoard>(*this);
}
std:: vector<bgf::Move<char>> xoBoard:: get_valid_moves(char symbol)const {
  std::vector<bgf::Move<char>> moves;
move.reserve(9-n_moves); //reserve a place in memory of the empty blanks for the game to be faster

for (int i=0 ;i<rows; ++i){
for(intj =0; j<columns;++j){ //passing by all rows and columns w nested loop
if (board[i][j]==blank){
moves.emplace_back(i,j,symbol);// for the player to know the empty amd valid moves
}
}
}
return moves;
}




  




