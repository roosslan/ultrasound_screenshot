#include <vcl.h>
#pragma hdrstop

#include <IniFiles.hpp>
#include <Dialogs.hpp>
#include <memory>
#include "unitOne.h"
#include "unitTwo.h"

#pragma package(smart_init)
#pragma resource "*.dfm"

Tform_main *form_main;

namespace {
    const int ScreenshotHotKey = 1;

    const UINT NoHotKeyRepeat = 0x4000;
    const UINT HotKeyModifiers = MOD_ALT | MOD_CONTROL | MOD_SHIFT | MOD_WIN;
    const char InvalidRegionMessage[] =
        "Enter a non-empty rectangle inside the virtual desktop.";

    bool ValidRegion(const TRect &region) {
        const int left = GetSystemMetrics(SM_XVIRTUALSCREEN);
        const int top = GetSystemMetrics(SM_YVIRTUALSCREEN);
        const __int64 right = (__int64)left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
        const __int64 bottom = (__int64)top + GetSystemMetrics(SM_CYVIRTUALSCREEN);

        return region.Left < region.Right && region.Top < region.Bottom &&
               region.Left >= left && region.Top >= top &&
               region.Right <= right && region.Bottom <= bottom;
    }
}

__fastcall Tform_main::Tform_main(TComponent *Owner)
    : TForm(Owner), FHotKeyRegistered(false), FCaptureInProgress(false) {
}

void __fastcall Tform_main::FormCreate(TObject *) {
    FIniPath = ExtractFilePath(Application->ExeName) + "fullscr.ini";
    std::auto_ptr<TIniFile> ini(new TIniFile(FIniPath));
    FRegion.Left = ini->ReadInteger("settings", "x1", 10);
    FRegion.Top = ini->ReadInteger("settings", "y1", 10);
    FRegion.Right = ini->ReadInteger("settings", "x2", 800);
    FRegion.Bottom = ini->ReadInteger("settings", "y2", 600);

    inputbox_x1->Text = IntToStr(FRegion.Left);
    inputbox_y1->Text = IntToStr(FRegion.Top);
    inputbox_x2->Text = IntToStr(FRegion.Right);
    inputbox_y2->Text = IntToStr(FRegion.Bottom);

    const int key = ini->ReadInteger("hotkey", "key", 'A');
    const int modifiers = ini->ReadInteger("hotkey", "modifiers", MOD_CONTROL);
    if (key < 1 || key > 254 || modifiers <= 0 ||
        (static_cast<UINT>(modifiers) & ~HotKeyModifiers) != 0) {
        ShowMessage("Invalid [hotkey] settings in fullscr.ini.");
        return;
    }

    FHotKeyRegistered = RegisterHotKey(Handle, ScreenshotHotKey,
                                       modifiers | NoHotKeyRepeat, key) != 0;
    // Older versions of Windows may reject the no-repeat flag.
    if (!FHotKeyRegistered && GetLastError() == ERROR_INVALID_PARAMETER)
        FHotKeyRegistered = RegisterHotKey(Handle, ScreenshotHotKey, modifiers, key) != 0;

    if (!FHotKeyRegistered)
        ShowMessage("Could not register the hotkey configured in fullscr.ini.");
}

void __fastcall Tform_main::FormDestroy(TObject *) {
    if (FHotKeyRegistered && HandleAllocated())
        UnregisterHotKey(Handle, ScreenshotHotKey);
}

void __fastcall Tform_main::WndProc(TMessage &Message) {
    if (Message.Msg == WM_HOTKEY && Message.WParam == ScreenshotHotKey) {
        Message.Result = 0;
        if (FHotKeyRegistered && !FCaptureInProgress && form_picture && !form_picture->Visible) {
            FCaptureInProgress = true;
            try {
                try {
                    Capture();
                }
                catch (Exception &error) {
                    Application->ShowException(&error);
                }
            }
            __finally {
                FCaptureInProgress = false;
            }
        }
        return;
    }

    TForm::WndProc(Message);
    if (Message.Msg == WM_GETMINMAXINFO) {
        MINMAXINFO *limits = reinterpret_cast<MINMAXINFO *>(Message.LParam);
        limits->ptMaxTrackSize.x = GetSystemMetrics(SM_CXSCREEN) + Width - ClientWidth;
        limits->ptMaxTrackSize.y = GetSystemMetrics(SM_CYSCREEN) + Height - ClientHeight;
    }
}

void __fastcall Tform_main::Capture() {
    if (!ValidRegion(FRegion)) {
        ShowMessage(InvalidRegionMessage);
        return;
    }

    Graphics::TBitmap *shot = new Graphics::TBitmap;
    try {
        shot->Width = FRegion.Right - FRegion.Left;
        shot->Height = FRegion.Bottom - FRegion.Top;
        HDC desktop = GetDC(NULL);
        if (!desktop)
            throw Exception("Could not open the desktop device context.");

        BOOL copied;
        try {
            copied = BitBlt(shot->Canvas->Handle, 0, 0, shot->Width, shot->Height,
                            desktop, FRegion.Left, FRegion.Top, SRCCOPY);
        }
        __finally {
            ReleaseDC(NULL, desktop);
        }

        if (!copied)
            throw Exception("Could not capture the selected screen rectangle.");

        form_picture->picture_uzi->Picture->Assign(shot);
    }
    __finally {
        delete shot;
    }

    form_picture->Show();
    form_picture->BringToFront();
    if (!SetForegroundWindow(form_picture->Handle))
        FlashWindow(Application->Handle, TRUE);
}

void __fastcall Tform_main::btn_saveClick(TObject *) {
    TRect region;
    try {
        region.Left = StrToInt(inputbox_x1->Text);
        region.Top = StrToInt(inputbox_y1->Text);
        region.Right = StrToInt(inputbox_x2->Text);
        region.Bottom = StrToInt(inputbox_y2->Text);
    }
    catch (EConvertError &) {
        ShowMessage("Enter integer coordinates.");
        return;
    }

    if (!ValidRegion(region)) {
        ShowMessage(InvalidRegionMessage);
        return;
    }

    std::auto_ptr<TIniFile> ini(new TIniFile(FIniPath));
    ini->WriteInteger("settings", "x1", region.Left);
    ini->WriteInteger("settings", "y1", region.Top);
    ini->WriteInteger("settings", "x2", region.Right);
    ini->WriteInteger("settings", "y2", region.Bottom);
    FRegion = region;
}
