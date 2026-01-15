#ifndef KingH
#define KingH
#include "Piece.h"
class King : public Piece {
	bool firstMove;
public:
	King() : Piece(NoneColor, -1, -1, Type::King), firstMove(true) {}
	King(Color c, int x, int y) : Piece(c, x, y, Type::King), firstMove(true) {}
	bool move(Board& board, int i, int j);
};
#endif
