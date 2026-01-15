#ifndef QueenH
#define QueenH
#include "Piece.h"
class Queen : public Piece {
public:
	Queen() : Piece(NoneColor, -1, -1, Type::Queen) {}
	Queen(Color c, int x, int y) : Piece(c, x, y, Type::Queen) {}
	bool move(Board& board, int i, int j);
};
#endif
