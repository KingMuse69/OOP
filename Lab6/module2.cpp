#include "module2.h"
#include "resource.h"

#define ID_NEXT_WINDOW 5001
#define ID_BACK_WINDOW 5002

static INT_PTR CALLBACK DialogStep2Proc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

static INT_PTR CALLBACK DialogStep1Proc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_INITDIALOG:
        return TRUE;
    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_BTN_NEXT) {
            EndDialog(hDlg, ID_NEXT_WINDOW);
            return TRUE;
        }
        else if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static INT_PTR CALLBACK DialogStep2Proc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_INITDIALOG:
        return TRUE;
    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_BTN_BACK) {
            EndDialog(hDlg, ID_BACK_WINDOW);
            return TRUE;
        }
        else if (LOWORD(wParam) == IDOK) {
            EndDialog(hDlg, IDOK);
            return TRUE;
        }
        else if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

bool RunModule2(HWND hWndParent) {
    HINSTANCE hInstance = GetModuleHandle(NULL);
    while (true) {
        INT_PTR res1 = DialogBox(hInstance, MAKEINTRESOURCE(IDD_DIALOG_STEP1), hWndParent, DialogStep1Proc);
        if (res1 == ID_NEXT_WINDOW) {
            INT_PTR res2 = DialogBox(hInstance, MAKEINTRESOURCE(IDD_DIALOG_STEP2), hWndParent, DialogStep2Proc);
            if (res2 == ID_BACK_WINDOW) {
                continue;
            }
            break;
        }
        break;
    }
    return true;
}