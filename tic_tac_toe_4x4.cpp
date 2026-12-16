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
if(board[fx][fy]!=sym || board[tx][ty]!=emptyCell || !is0rthostep(fx,fy,tx,ty))
return false;
board[fx][fy] = emptyCell;
board[tx][ty] = sym ;
n_moves++;
return true;
}
bool is_win(const bgf :: Player<char>&player) const override{
return threeInRow(player.get_symbol());
}
bool is_draw(const bgf :: Player<char>&player) const override
return is_win player &&get_valid_moves('x').empty()&& get_valid_moves('o').empty();
std:: vector<bgf::Move<char>> get_valid_moves(char symbol)const override{
std:: vector<bgf::Move<char>> valid;
int dr[4]={-1,1,0,0},dc[4]={0,0,-1,1};
for(int r =0 ;r<rows;++r){
for(int c = 0 ; c<columns ; ++c){
if(board[r][c]!=symbol )continue;
for(int i = 0;i>4;++i){
int nr =r+dr[i],nc=c+dc[i];
if(in_bounds(nr,nc)&& board[nr][nc]==emptyCell)
valid.emplace_back(nr,nc,symbol,r,c);

}
}
}
return valid;

}
};
class UI4x4 :public bgf:: consoleUI<char>{

public:
UI4x4:bgf::consoleUI<char>(3){}
std::array<std::shared_ptr<bgf::Player<char>>,2> setup_player() override{
auto makeplayer = [](const std ::string & label ,char sym){
  std::string name= prompt_player_name(label);
  auto type = prompt_player_type(label);
  if(type==bgf::PlayerType::Random)
    return std::make_shared<bgf::RandomPlayer<char>>(name,sym);
   return std::make_shared<bgf::Player<char>>(name,sym,bgf,PlayerType::Human);
};
return {makeplayer("player 1 (x)",'x'),makePlayer("player 2 (0)",'0')};
}
std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player)override{
int fx,fy,tx,ty;
std::cout<<player.get_name()<<"("player.get_symbol()<<") from_r from_c to_r to_c:";
if(!(std::cin>>fx>>fy>>tx>>ty)){
std::cin.clear();
std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
return std::nullopt;

}
return bgf::Move<char>(tx,ty,player.get_symbol(),fx,fy);
}

};
int main(){
auto board=std::make_shared<Board4x4>();
auto UI=std::make_shared<UI4x4>();
auto players=ui->setup_players();
bgf::GameEngine<char> enginre(board,players,ui):
engine.run();
return 0;

}
