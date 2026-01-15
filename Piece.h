#ifndef PieceH
#define PieceH
struct piecePosition {
	int x;
	int y;
};

enum Color {
	NoneColor,
	Black,
	White
};

enum class Type {
	none,
	Pawn,
	Bishop,
	Rook,
	Queen,
	Knight,
	King
};

enum class Promotion {
	Pawn,
	Bishop,
	Rook,
	Queen,
	Knight
};
class Board;
class Piece {
protected:
	Color color;
	piecePosition pos;
	Type type;
public:
	Piece() : color(NoneColor), pos{-1, -1}, type(Type::none) {}
	Piece(Color color, int x, int y, Type t) : color(color), pos{x, y}, type(t) {}
	virtual ~Piece() = default;
	void setPosition(int newX, int newY) { pos.x=newX; pos.y=newY; }
	Color getColor() const { return color; }
	piecePosition getPos() const { return pos; }
	Type getType() const { return type; }

	virtual bool move(Board& board, int i, int j) = 0;
};
#endif
