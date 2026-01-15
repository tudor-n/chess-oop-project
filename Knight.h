#ifndef KnightH
#define KnightH
#include "Piece.h"
class Knight : public Piece {
public:
	Knight() : Piece(NoneColor, -1, -1, Type::Knight) {}
	Knight(Color c, int x, int y) : Piece(c, x, y, Type::Knight) {}
	bool move(Board& board, int i, int j);
};
#endif
