#include "King.h"
#include "Board.h"
bool King::move(Board &board, int i, int j){
	if (board.isInBounds(i, j)){
		int multiplierX = (pos.x > i) ? 1 : -1;
		int multiplierY = (pos.y > j) ? 1 : -1;
		if(board.wouldMoveExposeCheck(pos.x, pos.y, i, j, color)) return false;
		if(firstMove&&i==pos.x&&board.isWayFree(pos.x,pos.y,pos.x,0)&&j==2){
		  if(board.isSquareAttacked(i, 3, color)) return false;
		  if(board.queensidecastling(pos.x,pos.y,i,j,this)){
			pos.x=i;
			pos.y=j;
			board.updateInternalKingPos(i,j,color);
			firstMove=false;
			return true;
		}
		}
		if(firstMove&&i==pos.x&&board.isWayFree(pos.x,pos.y,pos.x,7)&&j==6){
		  if(board.isSquareAttacked(i, 5, color)) return false;
		  if(board.kingsidecastling(pos.x,pos.y,i,j,this)){
			pos.x=i;
			pos.y=j;
			board.updateInternalKingPos(i,j,color);
			firstMove=false;
			return true;
		}
		}
		if(multiplierX*(pos.x-i)<=1&&multiplierY*(pos.y-j)<=1)
		if (board.isEmpty(i, j) || board.isEnemy(i, j, color)) {
				board.updateBoard(pos.x, pos.y, i, j, this);
				pos.x = i;
				pos.y = j;
				board.updateInternalKingPos(i,j,color);
				if(firstMove) firstMove=false;
				return true;
		  }
	}
	return false;
}