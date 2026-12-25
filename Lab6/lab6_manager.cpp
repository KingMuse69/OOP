#include "lab6_manager.h"
#include "resource.h"
#include <tchar.h>
#include <cstdio>

static Lab6Params g_params = { 6, 0, 100, 0, 100 };
static PROCESS_INFORMATION g_piObj2 = { 0 };
static PROCESS_INFORMATION g_piObj3 = { 0 };

static INT_PTR CALLBACK Lab6DlgProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_INITDIALOG:
        SetDlgItemInt(hDlg, IDC_EDIT_NPOINT, (UINT)g_params.nPoint, TRUE);
        SetDlgItemInt(hDlg, IDC_EDIT_XMIN, (UINT)g_params.xMin, TRUE);
        SetDlgItemInt(hDlg, IDC_EDIT_XMAX, (UINT)g_params.xMax, TRUE);
        SetDlgItemInt(hDlg, IDC_EDIT_YMIN, (UINT)g_params.yMin, TRUE);
        SetDlgItemInt(hDlg, IDC_EDIT_YMAX, (UINT)g_params.yMax, TRUE);
        return TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK) {
            BOOL ok1 = FALSE, ok2 = FALSE, ok3 = FALSE, ok4 = FALSE, ok5 = FALSE;
            int nP = (int)GetDlgItemInt(hDlg, IDC_EDIT_NPOINT, &ok1, TRUE);
            int xMn = (int)GetDlgItemInt(hDlg, IDC_EDIT_XMIN, &ok2, TRUE);
            int xMx = (int)GetDlgItemInt(hDlg, IDC_EDIT_XMAX, &ok3, TRUE);
            int yMn = (int)GetDlgItemInt(hDlg, IDC_EDIT_YMIN, &ok4, TRUE);
            int yMx = (int)GetDlgItemInt(hDlg, IDC_EDIT_YMAX, &ok5, TRUE);

            if (ok1 && ok2 && ok3 && ok4 && ok5 && nP > 0 && xMn < xMx && yMn < yMx) {
                g_params = { nP, xMn, xMx, yMn, yMx };
                EndDialog(hDlg, IDOK);
            }
            else {
                MessageBox(hDlg, _T("Check parameters (nPoint > 0, min < max)"), _T("Input Error"), MB_ICONWARNING);
            }
            return TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static void EnsureProcessRunning(const TCHAR* exeName, const TCHAR* windowTitle, PROCESS_INFORMATION& pi, int x, int y, int w, int h) {
    HWND hExisting = FindWindow(NULL, windowTitle);
    if (!hExisting) {
        STARTUPINFO si = { sizeof(STARTUPINFO) };
        TCHAR cmd[MAX_PATH];
        _tcscpy_s(cmd, exeName);
        if (CreateProcess(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
            Sleep(300);
            hExisting = FindWindow(NULL, windowTitle);
        }
    }
    if (hExisting) {
        MoveWindow(hExisting, x, y, w, h, TRUE);
        ShowWindow(hExisting, SW_SHOW);
    }
}

static void SendDataToObject2(const Lab6Params& p) {
    HWND hObj2 = FindWindow(NULL, _T("Object2 - Points Generator"));
    if (hObj2) {
        COPYDATASTRUCT cds = { 0 };
        cds.dwData = 1;
        cds.cbData = sizeof(Lab6Params);
        cds.lpData = (PVOID)&p;
        SendMessage(hObj2, WM_COPYDATA, 0, (LPARAM)&cds);
    }
}

static void NotifyObject3ToDraw() {
    HWND hObj3 = FindWindow(NULL, _T("Object3 - Plot Viewer"));
    if (hObj3) {
        PostMessage(hObj3, WM_APP + 1, 0, 0);
    }
}

void RunLab6Manager(HINSTANCE hInst, HWND hParent) {
    if (DialogBox(hInst, MAKEINTRESOURCE(IDD_DIALOG_LAB6), hParent, Lab6DlgProc) == IDOK) {
        EnsureProcessRunning(_T("Object2.exe"), _T("Object2 - Points Generator"), g_piObj2, 100, 120, 420, 360);
        SendDataToObject2(g_params);
        Sleep(200);

        EnsureProcessRunning(_T("Object3.exe"), _T("Object3 - Plot Viewer"), g_piObj3, 540, 120, 500, 420);
        NotifyObject3ToDraw();
    }
}

void CleanupLab6Processes() {
    HWND hObj2 = FindWindow(NULL, _T("Object2 - Points Generator"));
    if (hObj2) {
        PostMessage(hObj2, WM_CLOSE, 0, 0);
    }
    HWND hObj3 = FindWindow(NULL, _T("Object3 - Plot Viewer"));
    if (hObj3) {
        PostMessage(hObj3, WM_CLOSE, 0, 0);
    }
    if (g_piObj2.hProcess) { CloseHandle(g_piObj2.hProcess); CloseHandle(g_piObj2.hThread); g_piObj2 = { 0 }; }
    if (g_piObj3.hProcess) { CloseHandle(g_piObj3.hProcess); CloseHandle(g_piObj3.hThread); g_piObj3 = { 0 }; }
}