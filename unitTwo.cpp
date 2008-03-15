#include <vcl.h>
#pragma hdrstop

#include "unitTwo.h"

#pragma package(smart_init)
#pragma resource "*.dfm"

Tform_picture *form_picture;

__fastcall Tform_picture::Tform_picture(TComponent *Owner)
    : TForm(Owner) {
}

void __fastcall Tform_picture::FormKeyPress(TObject *, char &Key) {
    if (Key == 27) {
        Key = 0;
        Close();
    }
}

void __fastcall Tform_picture::FormShow(TObject *) {
    SetBounds(0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
}

void __fastcall Tform_picture::PictureClick(TObject *) {
    Close();
}
