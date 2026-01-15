#ifndef GameH
#define GameH
#include "Board.h"
class Game{
	 Board board;
	 Color currentTurn;
   public:
   Game(): currentTurn(White) {}
   bool makeMove(int x, int y, int i, int j){
	   if(board.isEmpty(x,y)) return false;

	   Piece* piece = board.getPiece(x,y);

	   if(piece->getColor()!=currentTurn) return false;
	   if(piece->move(board, i, j)){
		   currentTurn=(currentTurn==White) ? Black : White;
		   return true;
	   }
	   else return false;
   }
   Color getCurrentTurn() { return currentTurn; }
   Piece* getPiece(int i,int j) { return board.getPiece(i,j);}
   Board getBoard() {return board;}

   bool isGameOver() {
	   if(board.isCheckmate(currentTurn)){
		  return true;
	   }
	   if(board.isStalemate(currentTurn)){
		  return true;
	   }
	return false;
   }
};
#endif
