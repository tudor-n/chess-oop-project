#include "Queen.h"
#include "Board.h"
bool Queen::move(Board &board, int i, int j){
   if(board.wouldMoveExposeCheck(pos.x, pos.y, i, j, color)) return false;
	if(board.isInBounds(i,j)){
	  if((j-i==pos.y-pos.x||i+j==pos.x+pos.y||j==pos.y||i==pos.x)&&board.isWayFree(pos.x, pos.y, i, j)){
	   if(board.isEmpty(i,j)||board.isEnemy(i,j,color)){
			board.updateBoard(pos.x, pos.y, i, j, this);
			pos.x = i;
			pos.y = j;
			return true;
	   }
	  }
	}
	return false;
}