object form_main: Tform_main
  Left = 385
  Top = 114
  Width = 138
  Height = 209
  Caption = 'form_main'
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  WindowState = wsMinimized
  OnCreate = FormCreate
  OnDestroy = FormDestroy
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 3
    Top = 99
    Width = 115
    Height = 26
    Caption = 'Rasa absoluteopenbsd@ya.ru'
    WordWrap = True
  end
  object Label2: TLabel
    Left = 6
    Top = 12
    Width = 13
    Height = 13
    Caption = 'X1'
  end
  object Label3: TLabel
    Left = 6
    Top = 36
    Width = 13
    Height = 13
    Caption = 'Y1'
  end
  object Label4: TLabel
    Left = 6
    Top = 57
    Width = 13
    Height = 13
    Caption = 'X2'
  end
  object Label5: TLabel
    Left = 6
    Top = 78
    Width = 13
    Height = 13
    Caption = 'Y2'
  end
  object inputbox_x1: TEdit
    Left = 21
    Top = 6
    Width = 80
    Height = 21
    TabOrder = 0
    Text = 'inputbox_x1'
  end
  object inputbox_y1: TEdit
    Left = 21
    Top = 30
    Width = 80
    Height = 21
    TabOrder = 1
    Text = 'inputbox_y1'
  end
  object inputbox_x2: TEdit
    Left = 21
    Top = 51
    Width = 80
    Height = 21
    TabOrder = 2
    Text = 'inputbox_x2'
  end
  object inputbox_y2: TEdit
    Left = 21
    Top = 72
    Width = 80
    Height = 21
    TabOrder = 3
    Text = 'inputbox_y2'
  end
  object btn_save: TButton
    Left = 16
    Top = 135
    Width = 89
    Height = 25
    Caption = #1057#1086#1093#1088#1072#1085#1080#1090#1100
    TabOrder = 4
    OnClick = btn_saveClick
  end
end
