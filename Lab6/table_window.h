#pragma once
#include <windows.h>

class TableWindow {
private:
    HWND hDlg;
    HINSTANCE hInstance;
public:
    TableWindow();
    void Create(HINSTANCE hInst, HWND hParent);
    void Close();
    void UpdateList();
    HWND GetHwnd() const { return hDlg; }
    bool IsOpen() const { return hDlg != NULL; }
};

extern TableWindow tableWindow;
