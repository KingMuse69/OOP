#include "module1.h"
#include "resource.h"

static INT_PTR CALLBACK Dialog1Proc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    static int scrollPos = 1;
    switch (message) {
    case WM_INITDIALOG:
        SendDlgItemMessage(hDlg, IDC_SCROLLBAR1, SBM_SETRANGE, 1, 100);
        SendDlgItemMessage(hDlg, IDC_SCROLLBAR1, SBM_SETPOS, 1, TRUE);
        scrollPos = 1;
        return TRUE;

    case WM_HSCROLL:
    {
        SCROLLINFO si;
        si.cbSize = sizeof(SCROLLINFO);
        si.fMask = SIF_ALL;
        HWND hSb = GetDlgItem(hDlg, IDC_SCROLLBAR1);
        GetScrollInfo(hSb, SB_CTL, &si);

        int nPos = si.nPos;
        int nCode = LOWORD(wParam);

        switch (nCode) {
        case SB_LINELEFT: nPos = max(1, nPos - 1); break;
        case SB_LINERIGHT: nPos = min(100, nPos + 1); break;
        case SB_PAGELEFT: nPos = max(1, nPos - 10); break;
        case SB_PAGERIGHT: nPos = min(100, nPos + 10); break;
        case SB_THUMBPOSITION:
        case SB_THUMBTRACK: nPos = HIWORD(wParam); break;
        }

        SetScrollPos(hSb, SB_CTL, nPos, TRUE);
        scrollPos = nPos;
    }
    break;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK) {
            EndDialog(hDlg, scrollPos);
            return TRUE;
        }
        else if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, -1);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

int RunModule1(HWND hWndParent, int& outValue) {
    INT_PTR result = DialogBox(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_DIALOG_SCROLL), hWndParent, Dialog1Proc);
    if (result != -1) {
        outValue = (int)result;
        return 1;
    }
    return 0;
}