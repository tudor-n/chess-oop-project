#include "Rook.h"
#include "Board.h"
bool Rook::move(Board &board, int i, int j){
  if(board.wouldMoveExposeCheck(pos.x, pos.y, i, j, color)) return false;
	if(board.isInBounds(i,j)){
	 if((j==pos.y||i==pos.x)&&board.isWayFree(pos.x, pos.y, i, j)){
	   if(board.isEmpty(i,j)||board.isEnemy(i,j,color)){
			board.updateBoard(pos.x, pos.y, i, j, this);
			pos.x = i;
			pos.y = j;
			if(firstMove) firstMove=false;
			return true;
	   }
	 }
	}
	return false;
}
