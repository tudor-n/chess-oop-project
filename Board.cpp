#include "Board.h"

Board::Board() {
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 8; j++)
		{
			BoardMatrix[i][j] = nullptr;
		}
	for (int i = 0; i < 8; i++) {
		BoardMatrix[1][i] = new Pawn(Black, 1, i);
		BoardMatrix[6][i] = new Pawn(White, 6, i);
	}
	BoardMatrix[0][0] = new Rook(Black, 0, 0);
	BoardMatrix[0][7] = new Rook(Black, 0, 7);
	BoardMatrix[7][0] = new Rook(White, 7, 0);
	BoardMatrix[7][7] = new Rook(White, 7, 7);

	BoardMatrix[0][2] = new Bishop(Black, 0, 2);
	BoardMatrix[0][5] = new Bishop(Black, 0, 5);
	BoardMatrix[7][2] = new Bishop(White, 7, 2);
	BoardMatrix[7][5] = new Bishop(White, 7, 5);

	BoardMatrix[0][1] = new Knight(Black, 0, 1);
	BoardMatrix[0][6] = new Knight(Black, 0, 6);
	BoardMatrix[7][1] = new Knight(White, 7, 1);
	BoardMatrix[7][6] = new Knight(White, 7, 6);

	BoardMatrix[0][4] = new King(Black, 0, 4);
	blackKingPosition.x=0; blackKingPosition.y=4;
	BoardMatrix[7][4] = new King(White, 7, 4);
	whiteKingPosition.x=7; whiteKingPosition.y=4;

	BoardMatrix[0][3] = new Queen(Black, 0, 3);
	BoardMatrix[7][3] = new Queen(White, 7, 3);
}

Board::~Board() {
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 8; j++)
		{
			delete BoardMatrix[i][j];
		}
}

Piece* Board::getPiece(int x, int y) {
  if(!isInBounds(x, y)) return nullptr;
  return BoardMatrix[x][y];
}

void Board::updateInternalKingPos(int i, int j, Color color){
	if(color==White) {whiteKingPosition.x=i; whiteKingPosition.y=j;}
	else {blackKingPosition.x=i; blackKingPosition.y=j;}
}

bool Board::isEmpty(int i, int j) {
	return BoardMatrix[i][j] == nullptr;
}

bool Board::isEnemy(int i, int j, Color movepiececolor) {
	 return BoardMatrix[i][j] != nullptr && BoardMatrix[i][j]->getColor() != movepiececolor;
}

bool Board::isWayFree(int x, int y, int i, int j) {
	int dx = (i > x) ? 1 : (i < x) ? -1 : 0;
	int dy = (j > y) ? 1 : (j < y) ? -1 : 0;

	int currentX = x + dx;
	int currentY = y + dy;
	while (currentX != i || currentY != j) {
	  if (!isEmpty(currentX, currentY)) return false;
	  currentX += dx;
	  currentY += dy;
	}
	return true;
}

bool Board::isInBounds(int i,int j){
	if(i>=0&&i<=7&&j>=0&&j<=7) return true;
	else return  false;
}

void Board::updateBoard(int x, int y, int i, int j, Piece* current) {
	if (BoardMatrix[i][j] != nullptr) delete BoardMatrix[i][j];
	BoardMatrix[i][j] = current;
	BoardMatrix[x][y] = nullptr;
}

piecePosition Board::getKingPosition(Color color){
   return (color == White) ? whiteKingPosition : blackKingPosition;
}

bool Board::isKingChecked(Color color){
   piecePosition kingposition = getKingPosition(color);
   return isSquareAttacked(kingposition.x,kingposition.y,color);
}

bool Board::isSquareAttacked(int x, int y, Color color) {
	if (!isInBounds(x, y)) return false;
	for(int i = 0; i < 8; i++) {
	  for(int j = 0; j < 8; j++) {
		  Piece* p = BoardMatrix[i][j];
		  if(p != nullptr){
              if (i == x && j == y) continue;
			  if(p->getColor() != color){

				Type t = p->getType();

				if (t == Type::Pawn) {
					int dir = (p->getColor() == White) ? -1 : 1;
					if (x == i + dir && (y == j + 1 || y == j - 1))
						return true;
				}

				if (t == Type::Knight) {
					int dx = x - i;
					int dy = y - j;
					if ((dx == 2 && dy == 1) || (dx == 2 && dy == -1) ||
					(dx == -2 && dy == 1) || (dx == -2 && dy == -1) ||
					(dx == 1 && dy == 2) || (dx == 1 && dy == -2) ||
					(dx == -1 && dy == 2) || (dx == -1 && dy == -2))
					   return true;
				}

				if (t == Type::King) {
					int dx = (i > x) ? i - x : x - i;
					int dy = (j > y) ? j - y : y - j;
					if(dx <= 1 && dy <= 1)
						return true;
				}

				if (t == Type::Bishop) {
					if((j - i == y - x || i + j == x + y) && isWayFree(i, j, x, y))
						return true;
				}

				if (t == Type::Rook) {
					if((j == y || i == x) && isWayFree(i, j, x, y))
						return true;
				}

				if (t == Type::Queen) {
					if((j - i == y - x || i + j == x + y || j == y || i == x) && isWayFree(i, j, x, y))
						return true;
				}
			  }
			}
	 }
  }
return false;
}

bool Board::wouldMoveExposeCheck(int x, int y, int i, int j, Color color){
	Piece* current= BoardMatrix[x][y];
	Piece* next= BoardMatrix[i][j];
	piecePosition oldKingPosition;
	bool isKingMove = (current && current->getType() == Type::King);

	if(isKingMove) {
		  oldKingPosition = getKingPosition(color);
	}

	BoardMatrix[i][j] = current;
	BoardMatrix[x][y] = nullptr;

	if(isKingMove) {
		  updateInternalKingPos(i, j, color);
	}
	bool isInCheck = isKingChecked(color);
	BoardMatrix[i][j] = next;
	BoardMatrix[x][y] = current;

	if(isKingMove) {
	   updateInternalKingPos(oldKingPosition.x, oldKingPosition.y, color);
	}
	return isInCheck;
}

bool Board::isMoveLegal(int x, int y, int i, int j, Color color) {
	if(!isInBounds(i, j)) return false;

	Piece* piece = getPiece(x, y);
	if(wouldMoveExposeCheck(x, y, i, j, color)) return false;

	Type t = piece->getType();
	if(t == Type::King) {
		int dx = (x > i) ? x - i : i - x;
		int dy = (y > j) ? y - j : j - y;
		if(dx <= 1 && dy <= 1) {
		  if(!isSquareAttacked(i, j, color)) {
			if(isEmpty(i, j) || isEnemy(i, j, color)) {
				return true;
			}
		  }
		}
	}

	if(t == Type::Pawn) {
		 int dir = (color == White) ? -1 : 1;
		 if(y == j && isEmpty(i, j) && i == x + dir) {
			return true;
		 }
		 if(y == j && i == x + 2*dir) {
			if((color == White && x == 6) || (color == Black && x == 1)) {
			   if(isEmpty(i, j) && isWayFree(x, y, i, j)) {
                return true;
			   }
			}
		 }
		 if(i == x + dir && (j == y + 1 || j == y - 1)) {
			if(isEnemy(i, j, color)) {
				return true;
			}
		 }
	}
	if(t == Type::Knight) {
		 int dx = i - x;
		 int dy = j - y;
	   if((dx == 2 && dy == 1) || (dx == 2 && dy == -1) ||
	   (dx == -2 && dy == 1) || (dx == -2 && dy == -1) ||
	   (dx == 1 && dy == 2) || (dx == 1 && dy == -2) ||
	   (dx == -1 && dy == 2) || (dx == -1 && dy == -2)) {
		if(isEmpty(i, j) || isEnemy(i, j, color)) {
            return true;
		 }
		}
	}
	if(t == Type::Bishop) {
		if((j - i == y - x || i + j == x + y) && isWayFree(x, y, i, j)){
		if(isEmpty(i, j) || isEnemy(i, j, color)){
            return true;
		 }
		}
	}
	if(t == Type::Rook) {
		if((x == i || y == j) && isWayFree(x, y, i, j)){
		  if(isEmpty(i, j) || isEnemy(i, j, color)){
            return true;
		  }
		}
	}
	if(t == Type::Queen) {
	   if((j - i == y - x || i + j == x + y || x == i || y == j) && isWayFree(x, y, i, j)){
		  if(isEmpty(i, j) || isEnemy(i, j, color)){
			return true;
		  }
		}
	}
return false;
}

bool Board::hasLegalMoves(Color color) {
   for(int x = 0; x < 8; x++) {
	 for(int y = 0; y < 8; y++) {
		Piece* piece = getPiece(x, y);
		if(!piece || piece->getColor() != color) continue;
		for(int i = 0; i < 8; i++) {
			for(int j = 0; j < 8; j++) {
				if(isMoveLegal(x, y, i, j, color)) {
					return true;
				}
			}
        }
	 }
   }
return false;
}

bool Board::isCheckmate(Color color) {
   return isKingChecked(color) && !hasLegalMoves(color);
}

bool Board::isStalemate(Color color) {
   return !isKingChecked(color) && !hasLegalMoves(color);
}

bool Board::queensidecastling(int x, int y,int i, int j, Piece *king){
	Piece* piece = BoardMatrix[i][0];
	if(piece != nullptr) {
	Rook* rook = dynamic_cast<Rook*>(piece);
	if(!rook) return false;
	if(rook->getColor() != king->getColor()) return false;
	if(!rook->getFirstMove()) return false;

	BoardMatrix[i][j] = king;
	BoardMatrix[x][y] = nullptr;
	BoardMatrix[i][3] = piece;
	BoardMatrix[i][0] = nullptr;
	rook->setPosition(i, 3);
	rook->turnFirstMoveOff();
	return true;
	}
	else return false;
}

bool Board::kingsidecastling(int x, int y,int i, int j, Piece *king){
	Piece* piece = BoardMatrix[i][7];
	if(piece != nullptr) {
	Rook* rook = dynamic_cast<Rook*>(piece);
	if(!rook) return false;
	if(rook->getColor() != king->getColor()) return false;
	if(!rook->getFirstMove()) return false;

	BoardMatrix[i][j] = king;
	BoardMatrix[x][y] = nullptr;
	BoardMatrix[i][5] = piece;
	BoardMatrix[i][7] = nullptr;
	rook->setPosition(i, 5);
	rook->turnFirstMoveOff();
	return true;
	}
	else return false;
}

void Board::promotion(int x, int y, int i, int j, Promotion p) {
	if (BoardMatrix[i][j] != nullptr) delete BoardMatrix[i][j];
	Color c = BoardMatrix[x][y]->getColor();
	switch (p) {
		case Promotion::Queen:  BoardMatrix[i][j] = new Queen(c, i, j);  break;
		case Promotion::Rook:   BoardMatrix[i][j] = new Rook(c, i, j);   break;
		case Promotion::Bishop: BoardMatrix[i][j] = new Bishop(c, i, j); break;
		case Promotion::Knight: BoardMatrix[i][j] = new Knight(c, i, j); break;
	}
	delete BoardMatrix[x][y];
	BoardMatrix[x][y] = nullptr;
}
