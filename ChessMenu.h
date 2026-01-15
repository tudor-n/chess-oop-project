//---------------------------------------------------------------------------

#ifndef ChessMenuH
#define ChessMenuH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TStartMenu : public TForm
{
__published:	// IDE-managed Components
	TPanel *Panel1;
private:	// User declarations
public:		// User declarations
	__fastcall TStartMenu(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TStartMenu *StartMenu;
//---------------------------------------------------------------------------
#endif
