#ifndef BishopH
#define BishopH
#include "Piece.h"
class Bishop : public Piece {
public:
	Bishop() : Piece(NoneColor, -1, -1, Type::Bishop) {}
	Bishop(Color c, int x, int y) : Piece(c, x, y, Type::Bishop) {}
	bool move(Board& board, int i, int j);
};
#endif
