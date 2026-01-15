#include "Pawn.h"
#include "Board.h"
bool Pawn::move(Board& board, int i, int j){
	int direction = (color == White) ? -1 : 1;
	int lastRow = (color == White) ? 0 : 7;
	if(board.wouldMoveExposeCheck(pos.x, pos.y, i, j, color)) return false;
	if(board.isInBounds(i,j)){
	if (j == pos.y && board.isEmpty(i, j)) {
		if (firstMove && pos.x * direction * (-1) + i * direction == 2 && board.isWayFree(pos.x, pos.y, i, j)) {
			board.updateBoard(pos.x, pos.y, i, j, this);
			pos.x = i;
			pos.y = j;
			firstMove = false;
			return true;
		}
		if (pos.x * direction * (-1) + i * direction == 1) {
			if(i!=lastRow) board.updateBoard(pos.x, pos.y, i, j, this);
			else {board.promotion(pos.x, pos.y, i, j, Promotion::Queen); return true;}
			pos.x = i;
			pos.y = j;
			if(firstMove) firstMove = false;
			return true;
		}
	}
	if (!board.isEmpty(i, j) && board.isEnemy(i, j, color) && i == pos.x + direction && (j == pos.y - 1 || j == pos.y + 1)) {
		if(i!=lastRow) board.updateBoard(pos.x, pos.y, i, j, this);
		else {board.promotion(pos.x, pos.y, i, j, Promotion::Queen); return true;}
		pos.x = i;
		pos.y = j;
		if (firstMove) firstMove = false;
		return true;
	}
	}
	return false;
}
