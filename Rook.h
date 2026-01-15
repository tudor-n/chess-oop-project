#ifndef RookH
#define RookH
#include "Piece.h"
class Rook : public Piece {
	bool firstMove;
public:
	Rook() : Piece(NoneColor, -1, -1, Type::Rook), firstMove(true) {}
	Rook(Color c, int x, int y) : Piece(c, x, y, Type::Rook), firstMove(true) {}
	bool getFirstMove() {return firstMove; }
	void turnFirstMoveOff() { firstMove=false;}
	bool move(Board& board, int i, int j);
};
#endif
