//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Chess.h"
#include "ChessLogic.h"
#include "UniCode.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfMain *fMain;
//---------------------------------------------------------------------------
__fastcall TfMain::TfMain(TComponent* Owner)
	: TForm(Owner), selectedRow(-1), selectedCol(-1), pieceSelected(false),
	  lastMoveExists(false)
{
	 DoubleBuffered = true;
	 gameInstance = new Game();

	 isMultiplayer = false;
	 myTurn = true;

	 UpdateBoardLayout();
}
void __fastcall TfMain:: UpdateBoardLayout() {
	int panelWidth = MainGamePanel->Width;
	int panelHeight = MainGamePanel->Height;

	int availableHeight = panelHeight - 60;

	int boardSize = std::min(panelWidth, availableHeight);
	int boardLeft = (panelWidth - boardSize) / 2 + 15.5;
	int boardTop = 60 + (availableHeight - boardSize) / 2;

	PaintBoxBoard->Left = boardLeft;
	PaintBoxBoard->Top = boardTop;
	PaintBoxBoard->Width = boardSize-25;
	PaintBoxBoard->Height = boardSize-25;

	statusMessage->Left = (panelWidth - statusMessage->Width) / 2;
	statusMessage->Top = 16;
}
//---------------------------------------------------------------------------
void __fastcall TfMain::PaintBoxBoardPaint(TObject *Sender)
{
   TCanvas *c=PaintBoxBoard->Canvas;
   TRect r=PaintBoxBoard->ClientRect;
   int N=8;
   int width=r.Right-r.Left;
   int height=r.Bottom-r.Top;
   int s=std::max(1, std::min(width,height)/N);
   int boardWidth=s*N;
   int boardHeight=s*N;
   int x0=r.Left+(width-boardWidth)/2;
   int y0=r.Top+(height-boardHeight)/2;

   bool shouldFlip = (isMultiplayer && csClient->Active);

   c->Brush->Color=clMedGray;
   c->FillRect(r);

   TColor light=(TColor)RGB(233,224,166);
   TColor dark =(TColor)RGB(77,47,21);
   TColor highlight=(TColor)RGB(180, 200, 110);
   TColor highlightdark=(TColor)RGB(60, 100, 50);
   TColor highlight1 = (TColor)RGB(170, 200, 130);
   TColor highlightdark1 = (TColor)RGB(70, 90, 60);
   const wchar_t* pieceSymbol;
   c->Pen->Style=psClear;

   for(int i=0;i<N;i++)
   for(int j=0;j<N;j++){
	  int visualRow = shouldFlip ? (7-i) : i;
	  int visualCol = shouldFlip ? (7-j) : j;

	  int squareLeft = x0 + visualCol*s;
	  int squareTop = y0 + visualRow*s;
	  int squareRight = squareLeft + s;
	  int squareBottom = squareTop + s;

	  bool isDark = ((i+j)&1)!=0;

	  if (pieceSelected && selectedRow == i && selectedCol == j) {
		  c->Brush->Color = isDark? highlightdark : highlight;
	  } else if (lastMoveExists && ((i == lastMoveFromRow && j == lastMoveFromCol) || (i == lastMoveToRow && j == lastMoveToCol))) {
		  c->Brush->Color = isDark? highlightdark1 : highlight1;
	  }
	  else {
		  c->Brush->Color = isDark ? dark : light;
	  }
	  c->FillRect(TRect(squareLeft, squareTop, squareRight, squareBottom));
	 // int squareLeft = x0 + j * s;
	  //int squareTop = y0 + i * s;
	  //int squareRight = x0 + (j + 1) * s;
	  //int squareBottom = y0 + (i + 1) * s;
	  if(Symbols::getSymbol(gameInstance->getPiece(i,j))!=Symbols::EMPTY_SQUARE){
				   pieceSymbol = Symbols::getSymbol(gameInstance->getPiece(i,j));
				   c->Font->Name = "Arial";
				   c->Font->Size = s / 1.85;
				   TSize textSize = c->TextExtent(pieceSymbol);
				   int textX = squareLeft + (s - textSize.cx) / 2;
				   int textY = squareTop + (s - textSize.cy) / 2;
				   if(gameInstance->getPiece(i,j)->getColor() == White){
				   c->Font->Color = (TColor)RGB(180, 155, 110);
				   }
				   else {
				   c->Font->Color = (TColor)RGB(25, 25, 25);
				   }
				   c->TextOut(textX, textY, pieceSymbol);
	  }
   }
}
//---------------------------------------------------------------------------

void __fastcall TfMain::PaintBoxBoardMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y)
{
	 if (Button != mbLeft) return;
	 if(isMultiplayer){
	   if(!myTurn) {
		   ShowMessage("It is not your turn!");
		   return;
       }
	 }
	TRect r = PaintBoxBoard->ClientRect;
	int N = 8;
	int width = r.Right - r.Left;
	int height = r.Bottom - r.Top;
	int s = std::max(1, std::min(width, height) / N);
	int boardWidth = s * N;
	int boardHeight = s * N;
	int x0 = r.Left + (width - boardWidth) / 2;
	int y0 = r.Top + (height - boardHeight) / 2;
   //	int col = (X - x0) / s;
	//int row = (Y - y0) / s;

	int clickCol = (X - x0) / s;
	int clickRow = (Y - y0) / s;

	bool shouldFlip = (isMultiplayer && csClient->Active);
	int col = shouldFlip ? (7- clickCol) : clickCol;
	int row = shouldFlip ? (7-clickRow) : clickRow;
	if (col < 0 || col >= N || row < 0 || row >= N) return;

	if(isMultiplayer && !pieceSelected) {
		Piece *p = gameInstance->getPiece(row,col);
		if(p) {
			bool isWhitePiece = (p->getColor() == White);
			if((ssServer->Active && !isWhitePiece) || (csClient->Active && isWhitePiece)) {
				statusMessage->Caption = "You can only move your own pieces!";
				return;
			}
        }
	}

	if (!pieceSelected) {
		Piece* clickedPiece = gameInstance->getPiece(row, col);
		if (clickedPiece != nullptr) {
			selectedRow = row;
			selectedCol = col;
			pieceSelected = true;
			//statusMessage->Caption = "Piece selected";
		}
	}
	else {
		bool moveSuccess = gameInstance->makeMove(selectedRow, selectedCol, row, col);
		if (moveSuccess) {
			if(gameInstance->isGameOver()) {
				if(gameInstance->getBoard().isStalemate(gameInstance->getCurrentTurn())) statusMessage->Caption = "STALEMATE!";
				else if(gameInstance->getCurrentTurn()==Color::White) statusMessage->Caption = "BLACK WON!";
				else  statusMessage->Caption = "WHITE WON!";
			}
			else if(gameInstance->getCurrentTurn()==Color::White) statusMessage->Caption = "White's Turn!";
			else statusMessage->Caption = "Black's Turn!";
			lastMoveFromRow = selectedRow;
			lastMoveFromCol = selectedCol;
			lastMoveToRow = row;
			lastMoveToCol = col;
			lastMoveExists = true;
			pieceSelected = false;

			if(isMultiplayer) {
				SendMove(selectedRow, selectedCol, row, col);
				myTurn = false;
				if(!gameInstance->isGameOver()) statusMessage->Caption = "Opponent's Turn...";
			}

			selectedRow = -1;
			selectedCol = -1;
		} else {
			Piece* clickedPiece = gameInstance->getPiece(row, col);
			if (clickedPiece != nullptr) {
				selectedRow = row;
				selectedCol = col;
			} else {
				pieceSelected = false;
				selectedRow = -1;
				selectedCol = -1;
			}
		}
	}
	PaintBoxBoard->Invalidate();
}

//---------------------------------------------------------------------------



void __fastcall TfMain::FormResize(TObject *Sender)
{
	UpdateBoardLayout();
	PaintBoxBoard->Invalidate();
}
//---------------------------------------------------------------------------

void __fastcall TfMain::btnHostClick(TObject *Sender)
{
	ssServer->Port=2000;
	ssServer->Active=true;

	isMultiplayer = true;
	myTurn = true;
	statusMessage->Caption = "Hosting on port 2000.";

	delete gameInstance;
	gameInstance = new Game();
	PaintBoxBoard->Invalidate();
}
//---------------------------------------------------------------------------

void __fastcall TfMain::btnJoinClick(TObject *Sender)
{
	String ipAddress = "127.0.0.1";
	if(InputQuery("Connect to Server", "Enter IP Address:", ipAddress)){
	  csClient->Address = ipAddress;
	  csClient->Port = 2000;
	  csClient->Active = true;

	  isMultiplayer = true;
	  myTurn = false;
	  statusMessage->Caption = "Connected to " + ipAddress + ".";

	  delete gameInstance;
	  gameInstance = new Game();
	  PaintBoxBoard->Invalidate();
	}
}
//---------------------------------------------------------------------------

void __fastcall TfMain::ssServerClientRead(TObject *Sender, TCustomWinSocket *Socket)

{
	String receivedText = Socket->ReceiveText();
	ProcessMoveString(receivedText);

}
//---------------------------------------------------------------------------

void __fastcall TfMain::csClientRead(TObject *Sender, TCustomWinSocket *Socket)
{
	String receivedText = Socket->ReceiveText();
	ProcessMoveString(receivedText);
}
//---------------------------------------------------------------------------

void TfMain::ProcessMoveString(String moveStr) {
	TStringList *parts = new TStringList();
	parts->Delimiter = ' ';
	parts->DelimitedText = moveStr;

	if (parts->Count >=4) {
	   int r1 = parts->Strings[0].ToInt();
	   int c1 = parts->Strings[1].ToInt();
	   int r2 = parts->Strings[2].ToInt();
	   int c2 = parts->Strings[3].ToInt();

	   gameInstance->makeMove(r1,c1,r2,c2);

	   lastMoveFromRow = r1; lastMoveFromCol = c1;
	   lastMoveToRow = r2; lastMoveToCol = c2;
	   lastMoveExists = true;
	   pieceSelected = false;
	   selectedRow = -1; selectedCol = -1;

	   if(gameInstance->isGameOver()) {
		   if(gameInstance->getBoard().isStalemate(gameInstance->getCurrentTurn()))
			  statusMessage->Caption = "STALEMATE!";
		   else if(gameInstance->getCurrentTurn()==Color::White)
				statusMessage->Caption = "BLACK WON!";
			else
				statusMessage->Caption = "WHITE WON!";
			myTurn = false;
	   }
	   else{
		   myTurn = true;
		   statusMessage->Caption = "Your Turn!";
	   }
	   PaintBoxBoard->Invalidate();
	}
	delete parts;
}

void TfMain::SendMove(int r1, int c1, int r2, int c2){
	String msg = IntToStr(r1) + " " + IntToStr(c1) + " " + IntToStr(r2) + " " + IntToStr(c2);

	if(ssServer->Active) {
	   for(int i=0; i< ssServer->Socket->ActiveConnections;i++) {
		   ssServer->Socket->Connections[i]->SendText(msg);
	   }
	}
	else if(csClient->Active){
	   csClient->Socket->SendText(msg);
	}
}
