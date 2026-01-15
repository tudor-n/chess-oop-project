#include "Knight.h"
#include "Board.h"
bool Knight::move(Board &board, int i, int j) {
   if(board.wouldMoveExposeCheck(pos.x, pos.y, i, j, color)) return false;
	if (board.isInBounds(i, j)) {
		int dx = i - pos.x;
		int dy = j - pos.y;
		if ((dx == 2 && dy == 1) || (dx == 2 && dy == -1) || (dx == -2 && dy == 1) ||
		(dx == -2 && dy == -1) ||(dx == 1 && dy == 2) || (dx == 1 && dy == -2) ||
		(dx == -1 && dy == 2) || (dx == -1 && dy == -2)) {
			if (board.isEmpty(i, j) || board.isEnemy(i, j, color)) {
				board.updateBoard(pos.x, pos.y, i, j, this);
				pos.x = i;
				pos.y = j;
				return true;
			}
		}
	}
	return false;
}
