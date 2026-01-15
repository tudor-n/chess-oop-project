#ifndef BoardH
#define BoardH
#include "Piece.h"
#include "Pawn.h"
#include "Knight.h"
#include "Rook.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"

class Board {
	Piece* BoardMatrix[8][8];
	piecePosition whiteKingPosition, blackKingPosition;

public:
	Board();
	~Board();
	Piece* getPiece(int x, int y);
	void updateInternalKingPos(int i, int j, Color color);

	bool isEmpty(int i, int j);
	bool isEnemy(int i, int j, Color movepiececolor);
	bool isWayFree(int x, int y, int i, int j);
	bool isInBounds(int i, int j);

	void promotion(int x, int y, int i, int j, Promotion piecetype);
	bool queensidecastling(int x, int y, int i, int j, Piece* king);
	bool kingsidecastling(int x, int y, int i, int j, Piece* king);

	void updateBoard(int x, int y, int i, int j, Piece* current);
	piecePosition getKingPosition(Color color);

	bool isKingChecked(Color color);
	bool isSquareAttacked(int x, int y, Color color);
	bool wouldMoveExposeCheck(int x, int y, int i, int j, Color color);
	bool isMoveLegal(int x, int y, int i, int j, Color color);
	bool hasLegalMoves(Color color);

	bool isCheckmate(Color color);
	bool isStalemate(Color color);
};
#endif
