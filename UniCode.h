#ifndef UniCodeH
#define UniCodeH
#include "ChessLogic.h"
class Symbols{
public:
	static constexpr const wchar_t* KING   = L"♚";
	static constexpr const wchar_t* QUEEN  = L"♛";
	static constexpr const wchar_t* ROOK   = L"♜";
	static constexpr const wchar_t* BISHOP = L"♝";
	static constexpr const wchar_t* KNIGHT = L"♞";
	static constexpr const wchar_t* PAWN   = L"♟";

	static constexpr const wchar_t* EMPTY_SQUARE = L" ";

	static const wchar_t* getSymbol(Piece* piece){
	  if(!piece) return EMPTY_SQUARE;
	  switch(piece->getType())
	  {
		 case Type::King: return KING;
		 case Type::Pawn: return PAWN;
		 case Type::Knight: return  KNIGHT;
		 case Type::Bishop: return BISHOP;
		 case Type::Rook: return ROOK;
		 case Type::Queen: return  QUEEN;
		 default: return EMPTY_SQUARE;
	  }
	}
};
#endif
