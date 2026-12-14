#include "BoardGame_framework.h"
#include <cmath>
#include <limits>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>


classBoard4x4 : public bgf : Board<char> 
{

private:
char EmptyCell =' ';
bool isOrthostep(int r1,int c1,int r2,int c2) const{
return (std ::abs(r2-r1)+std ::abs(c2-c1)) ==1;
}
bool threeInRow(char sym)const{
for(int r=0;r<Row ; ++r)
  for ( int c=0 ; c<=coulmns-3 ; ++c) {
    if(board[r][c]==sym&& board[r][c+1]== sym && board[r][c+2]==sym)
      return true;
  }
}
for(int c =0 ;c<coulmns ;++c){
  for(int r =0 ;r<row-3 ;++r){
    if(board[r][c]==sym && board[r+1][c]==sym && board[r+2][c]==sym)
      return 0 ;
  }
}
for(int r = 0 ; r<=rows-3 ; ++r){
  for(int c = 0 ;c <=coulmns-3 ; ++c){
    if(board[r][c]==sym&& board[r+1][c+1]==sym&& board[r+2][c+2]==sym)
      return true;
  }
}
for(int r = 0 ; r<=rows-3 ; ++r){
  for(int c =2 ; c < coulmns; ++c){
    if(board[r][c]==sym&& board[r+1][c-1]==sym&& board[r+2][c-2]==sym)
      return true;
  }
} 
return false;
blic:
board4x4() :bgf::board<char>(4,4,' '){
  board[0] = {'x','o','x','o'} ;
  board[3] = {'o','x','o','x'} ;
}
bool update_board(const bgf::Move<char>& move)override
if(!move.has_origin()) retun false;
int fx=*move.get_from_x(),fy=*move.get_from_y();
tx=move.get_x(),ty=move.get_y();
char sym = move.get_symbol();
if(!in_bounds(fx,fy)|| ! in _bounds(tx,ty)) return false ;
if(board[fx][fy]!=sym || board[tx][ty]!=emptyCell|| !is0rthostep(fx,fy,tx,ty))
return false;
board[fx][fy] = emptyCell;
board[tx][ty] = sym ;
n_moves++;
return true;
}
bool is_win(const bgf :: Player<char>&player) const override{
return threeInRow(player.get_symbol());
}
bool is_draw(const bgf :: Player<char>&player) const override<
}

}
