#include "table_window.h"
#include "resource.h"
#include "shape.h"

TableWindow tableWindow;

static INT_PTR CALLBACK TableDlgProc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam) {
    switch (Message) {
    case WM_INITDIALOG:
        tableWindow.UpdateList();
        return TRUE;
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) {
            tableWindow.Close();
            return TRUE;
        }
        break;
    }
    return FALSE;
}

TableWindow::TableWindow() : hDlg(NULL), hInstance(NULL) {}

void TableWindow::Create(HINSTANCE hInst, HWND hParent) {
    hInstance = hInst;
    if (!hDlg) {
        hDlg = CreateDialog(hInstance, MAKEINTRESOURCE(IDD_DIALOG_TABLE), hParent, TableDlgProc);
        ShowWindow(hDlg, SW_SHOW);
    }
    else {
        SetFocus(hDlg);
    }
}

void TableWindow::Close() {
    if (hDlg) {
        DestroyWindow(hDlg);
        hDlg = NULL;
    }
}

void TableWindow::UpdateList() {
    if (hDlg) {
        HWND hList = GetDlgItem(hDlg, IDC_LIST_TABLE);
        SendMessage(hList, LB_RESETCONTENT, 0, 0);

        const auto& shapes = MyEditor::GetInstance().GetShapes();
        for (size_t i = 0; i < shapes.size(); ++i) {
            std::string info = shapes[i]->GetInfo();
            wchar_t wbuf[256];
            MultiByteToWideChar(CP_ACP, 0, info.c_str(), -1, wbuf, 256);
            SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)wbuf);
        }
    }
}