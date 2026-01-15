//---------------------------------------------------------------------------

#ifndef ChessH
#define ChessH
#include "ChessLogic.h"
#include "UniCode.h"
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Imaging.pngimage.hpp>
#include <System.Win.ScktComp.hpp>
#include <Vcl.Menus.hpp>
//---------------------------------------------------------------------------
class TfMain : public TForm
{
__published:	// IDE-managed Components
	TPanel *MainGamePanel;
	TLabel *statusMessage;
	TPaintBox *PaintBoxBoard;
	TServerSocket *ssServer;
	TClientSocket *csClient;
	TMainMenu *MainMenu1;
	TMenuItem *Multiplayer1;
	TMenuItem *btnHost;
	TMenuItem *btnJoin;
	void __fastcall PaintBoxBoardPaint(TObject *Sender);
	void __fastcall PaintBoxBoardMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall FormResize(TObject *Sender);
	void __fastcall btnHostClick(TObject *Sender);
	void __fastcall btnJoinClick(TObject *Sender);
	void __fastcall ssServerClientRead(TObject *Sender, TCustomWinSocket *Socket);
	void __fastcall csClientRead(TObject *Sender, TCustomWinSocket *Socket);
private:	// User declarations
	 Game* gameInstance;
	 int selectedRow;
	 int selectedCol;
	 bool pieceSelected;
     int lastMoveFromRow, lastMoveFromCol;
	 int lastMoveToRow, lastMoveToCol;
	 bool lastMoveExists;
	 void UpdateBoardLayout();
	 bool isMultiplayer;
	 bool myTurn;
	 void ProcessMoveString(String moveStr);
	 void SendMove(int r1, int c1, int r2, int c2);
public:		// User declarations
	__fastcall TfMain(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfMain *fMain;
//---------------------------------------------------------------------------
#endif
