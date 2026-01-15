#ifndef PawnH
#define PawnH
#include "Piece.h"
class Pawn : public Piece {
	bool firstMove;
public:
	Pawn() : Piece(NoneColor, -1, -1, Type::Pawn), firstMove(true) {}
	Pawn(Color c, int x, int y) : Piece(c, x, y, Type::Pawn), firstMove(true) {}
	bool move(Board& board, int i, int j);
};
#endif
