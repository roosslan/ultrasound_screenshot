#ifndef unitOneH
#define unitOneH

#include <Forms.hpp>
#include <StdCtrls.hpp>
#include <Classes.hpp>
#include <Controls.hpp>

class Tform_main : public TForm
{
__published:
        TEdit *inputbox_x1;
        TEdit *inputbox_y1;
        TEdit *inputbox_x2;
        TEdit *inputbox_y2;
        TButton *btn_save;
    TLabel *Label1;
    TLabel *Label2;
    TLabel *Label3;
    TLabel *Label4;
    TLabel *Label5;

    void __fastcall FormCreate(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall btn_saveClick(TObject *Sender);

private:
    TRect FRegion;
    AnsiString FIniPath;
    bool FHotKeyRegistered;
    bool FCaptureInProgress;

    void __fastcall Capture();

protected:
    virtual void __fastcall WndProc(TMessage &Message);

public:
    __fastcall Tform_main(TComponent *Owner);
};

extern PACKAGE Tform_main *form_main;

#endif
