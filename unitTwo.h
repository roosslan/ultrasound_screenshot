#ifndef unitTwoH
#define unitTwoH

#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <Classes.hpp>
#include <Controls.hpp>

class Tform_picture : public TForm
{
__published:
        TImage *picture_uzi;

    void __fastcall FormKeyPress(TObject *Sender, char &Key);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall PictureClick(TObject *Sender);

public:
    __fastcall Tform_picture(TComponent *Owner);
};

extern PACKAGE Tform_picture *form_picture;

#endif
