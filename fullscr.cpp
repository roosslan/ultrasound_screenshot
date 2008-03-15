#include <vcl.h>
#pragma hdrstop

#include "unitOne.h"
#include "unitTwo.h"

USEFORM("unitOne.cpp", form_main);
USEFORM("unitTwo.cpp", form_picture);
//---------------------------------------------------------------------------
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    try
    {
        Application->Initialize();
        Application->CreateForm(__classid(Tform_main), &form_main);
                 Application->CreateForm(__classid(Tform_picture), &form_picture);
                 Application->Run();
    }
    catch (Exception &error)
    {
        Application->ShowException(&error);
    }
    return 0;
}
