object fMain: TfMain
  Left = 0
  Top = 245
  Caption = 'GameWindow'
  ClientHeight = 878
  ClientWidth = 858
  Color = clBtnFace
  Constraints.MinHeight = 400
  Constraints.MinWidth = 400
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Menu = MainMenu1
  Position = poDesigned
  OnResize = FormResize
  TextHeight = 15
  object MainGamePanel: TPanel
    Left = 0
    Top = 0
    Width = 858
    Height = 878
    Align = alClient
    Color = clBurlywood
    ParentBackground = False
    TabOrder = 0
    ExplicitWidth = 856
    ExplicitHeight = 870
    object statusMessage: TLabel
      Left = 352
      Top = 16
      Width = 133
      Height = 31
      Align = alCustom
      Caption = 'White'#39's Turn'
      Color = clSienna
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -23
      Font.Name = 'Segoe UI'
      Font.Style = [fsBold]
      ParentColor = False
      ParentFont = False
    end
    object PaintBoxBoard: TPaintBox
      Left = 128
      Top = 53
      Width = 600
      Height = 600
      Align = alCustom
      OnMouseDown = PaintBoxBoardMouseDown
      OnPaint = PaintBoxBoardPaint
    end
  end
  object ssServer: TServerSocket
    Active = False
    Port = 2000
    ServerType = stNonBlocking
    OnClientRead = ssServerClientRead
    Left = 760
    Top = 688
  end
  object csClient: TClientSocket
    Active = False
    ClientType = ctNonBlocking
    Port = 2000
    OnRead = csClientRead
    Left = 664
    Top = 704
  end
  object MainMenu1: TMainMenu
    Left = 512
    Top = 704
    object Multiplayer1: TMenuItem
      Caption = 'Multiplayer'
      object btnHost: TMenuItem
        Caption = 'Host Game'
        OnClick = btnHostClick
      end
      object btnJoin: TMenuItem
        Caption = 'Join Game'
        OnClick = btnJoinClick
      end
    end
  end
end
