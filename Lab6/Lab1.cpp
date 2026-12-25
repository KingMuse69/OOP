#include <windows.h>
#include <commctrl.h>
#include <tchar.h>
#include "resource.h"
#include "module1.h"
#include "module2.h"
#include "shape.h"
#include "table_window.h"
#include "lab6_manager.h"

#pragma comment(lib, "comctl32.lib")

TCHAR szResultText[256] = _T("Select tool via Toolbar or Menu (Lab 5)");
HWND hToolbar = NULL;

HWND CreateMyToolbar(HWND hWndParent) {
    TBADDBITMAP tbab;
    TBBUTTON tbb[7];

    HWND hTB = CreateWindowEx(0, TOOLBARCLASSNAME, NULL,
        WS_CHILD | WS_VISIBLE | TBSTYLE_TOOLTIPS | CCS_TOP,
        0, 0, 0, 0, hWndParent, (HMENU)IDC_TOOLBAR, GetModuleHandle(NULL), NULL);

    SendMessage(hTB, TB_BUTTONSTRUCTSIZE, (WPARAM)sizeof(TBBUTTON), 0);

    tbab.hInst = HINST_COMMCTRL;
    tbab.nID = IDB_STD_SMALL_COLOR;
    SendMessage(hTB, TB_ADDBITMAP, 0, (LPARAM)&tbab);

    ZeroMemory(tbb, sizeof(tbb));

    tbb[0] = { STD_FILENEW,  IDM_OBJ_POINT,      TBSTATE_ENABLED, TBSTYLE_BUTTON,{ 0 }, 0, (INT_PTR)_T("Point") };
    tbb[1] = { STD_FILEOPEN, IDM_OBJ_LINE,       TBSTATE_ENABLED, TBSTYLE_BUTTON,{ 0 }, 0, (INT_PTR)_T("Line") };
    tbb[2] = { STD_FILESAVE, IDM_OBJ_RECT,       TBSTATE_ENABLED, TBSTYLE_BUTTON,{ 0 }, 0, (INT_PTR)_T("Rectangle") };
    tbb[3] = { STD_PRINT,    IDM_OBJ_ELLIPSE,    TBSTATE_ENABLED, TBSTYLE_BUTTON,{ 0 }, 0, (INT_PTR)_T("Ellipse") };
    tbb[4] = { STD_FIND,     IDM_OBJ_LINECIRCLE, TBSTATE_ENABLED, TBSTYLE_BUTTON,{ 0 }, 0, (INT_PTR)_T("Line+Circ") };
    tbb[5] = { STD_REPLACE,  IDM_OBJ_CUBE,       TBSTATE_ENABLED, TBSTYLE_BUTTON,{ 0 }, 0, (INT_PTR)_T("Cube") };
    tbb[6] = { STD_DELETE,   IDM_EDIT_CLEAR,     TBSTATE_ENABLED, TBSTYLE_BUTTON,{ 0 }, 0, (INT_PTR)_T("Clear") };

    SendMessage(hTB, TB_ADDBUTTONS, (WPARAM)7, (LPARAM)&tbb);
    return hTB;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    MyEditor& editor = MyEditor::GetInstance();

    switch (message) {
    case WM_CREATE:
    {
        INITCOMMONCONTROLSEX icex = { sizeof(INITCOMMONCONTROLSEX), ICC_COOL_CLASSES | ICC_BAR_CLASSES };
        InitCommonControlsEx(&icex);
        hToolbar = CreateMyToolbar(hWnd);
    }
    break;

    case WM_SIZE:
        SendMessage(hToolbar, TB_AUTOSIZE, 0, 0);
        break;

    case WM_NOTIFY:
    {
        NMHDR* pnm = (NMHDR*)lParam;
        if (pnm->code == TTN_GETDISPINFO) {
            TOOLTIPTEXT* pttt = (TOOLTIPTEXT*)lParam;
            switch (pttt->hdr.idFrom) {
            case IDM_OBJ_POINT:      _tcscpy_s(pttt->szText, _T("Draw a Point")); break;
            case IDM_OBJ_LINE:       _tcscpy_s(pttt->szText, _T("Draw a Line")); break;
            case IDM_OBJ_RECT:       _tcscpy_s(pttt->szText, _T("Draw a Rectangle")); break;
            case IDM_OBJ_ELLIPSE:    _tcscpy_s(pttt->szText, _T("Draw an Ellipse")); break;
            case IDM_OBJ_LINECIRCLE: _tcscpy_s(pttt->szText, _T("Draw Line with Circles")); break;
            case IDM_OBJ_CUBE:       _tcscpy_s(pttt->szText, _T("Draw Cube Frame")); break;
            case IDM_EDIT_CLEAR:     _tcscpy_s(pttt->szText, _T("Clear Canvas")); break;
            }
        }
    }
    break;

    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        switch (wmId) {
        case IDM_ROBOTA1:
        {
            int val = 0;
            if (RunModule1(hWnd, val)) {
                _stprintf_s(szResultText, 256, _T("Task 1 result: %d"), val);
                InvalidateRect(hWnd, NULL, TRUE);
            }
        }
        break;

        case IDM_ROBOTA2:
            RunModule2(hWnd);
            _stprintf_s(szResultText, 256, _T("Task 2 completed"));
            InvalidateRect(hWnd, NULL, TRUE);
            break;

        case IDM_OBJ_POINT:
        case IDM_OBJ_LINE:
        case IDM_OBJ_RECT:
        case IDM_OBJ_ELLIPSE:
        case IDM_OBJ_LINECIRCLE:
        case IDM_OBJ_CUBE:
            editor.SetTool(wmId);
            _stprintf_s(szResultText, 256, _T("Active tool changed"));
            InvalidateRect(hWnd, NULL, TRUE);
            break;

        case IDM_EDIT_CLEAR:
            editor.Clear();
            tableWindow.UpdateList();
            _stprintf_s(szResultText, 256, _T("Canvas cleared"));
            InvalidateRect(hWnd, NULL, TRUE);
            break;

        case IDM_WINDOW_TABLE:
            tableWindow.Create(GetModuleHandle(NULL), hWnd);
            break;

        case IDM_FILE_SAVE:
            editor.SaveToFile(_T("shapes_report.txt"));
            _stprintf_s(szResultText, 256, _T("Shapes saved to shapes_report.txt"));
            InvalidateRect(hWnd, NULL, TRUE);
            break;

        case IDM_SYSTEM_RUN:
            RunLab6Manager(GetModuleHandle(NULL), hWnd);
            _stprintf_s(szResultText, 256, _T("Lab 6 executed (Object2 & Object3 updated)"));
            InvalidateRect(hWnd, NULL, TRUE);
            break;

        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;

    case WM_KEYDOWN:
        if (wParam == VK_DELETE) {
            editor.DeleteLast();
            tableWindow.UpdateList();
            _stprintf_s(szResultText, 256, _T("Last shape deleted"));
            InvalidateRect(hWnd, NULL, TRUE);
        }
        else if (wParam == 'C' && GetKeyState(VK_CONTROL) < 0) {
            editor.Clear();
            tableWindow.UpdateList();
            _stprintf_s(szResultText, 256, _T("Canvas cleared"));
            InvalidateRect(hWnd, NULL, TRUE);
        }
        break;

    case WM_LBUTTONDOWN:
        editor.StartDraw(LOWORD(lParam), HIWORD(lParam));
        break;

    case WM_MOUSEMOVE:
        if (editor.IsDrawing()) {
            editor.UpdateDraw(LOWORD(lParam), HIWORD(lParam));
            InvalidateRect(hWnd, NULL, TRUE);
        }
        break;

    case WM_LBUTTONUP:
        if (editor.IsDrawing()) {
            editor.EndDraw(LOWORD(lParam), HIWORD(lParam));
            tableWindow.UpdateList();
            InvalidateRect(hWnd, NULL, TRUE);
        }
        break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        TextOutW(hdc, 30, 50, szResultText, (int)_tcslen(szResultText));
        editor.DrawAll(hdc);

        if (editor.IsDrawing()) {
            HPEN hDashPen = CreatePen(PS_DASH, 1, RGB(100, 100, 100));
            HPEN hOldPen = (HPEN)SelectObject(hdc, hDashPen);
            HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

            int sX = editor.GetStartX(), sY = editor.GetStartY();
            int cX = editor.GetCurrentX(), cY = editor.GetCurrentY();
            int tool = editor.GetTool();

            if (tool == IDM_OBJ_LINE || tool == IDM_OBJ_LINECIRCLE) {
                MoveToEx(hdc, sX, sY, NULL);
                LineTo(hdc, cX, cY);
            }
            else if (tool == IDM_OBJ_RECT || tool == IDM_OBJ_CUBE) {
                Rectangle(hdc, sX, sY, cX, cY);
            }
            else if (tool == IDM_OBJ_ELLIPSE) {
                Ellipse(hdc, sX, sY, cX, cY);
            }

            SelectObject(hdc, hOldBrush);
            SelectObject(hdc, hOldPen);
            DeleteObject(hDashPen);
        }
        EndPaint(hWnd, &ps);
    }
    break;

    case WM_DESTROY:
        tableWindow.Close();
        editor.Clear();
        CleanupLab6Processes();
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

int APIENTRY _tWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPTSTR lpCmdLine, _In_ int nCmdShow) {
    WNDCLASSEX wcex;
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, IDI_APPLICATION);
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCE(1);
    wcex.lpszClassName = _T("Lab5Class");
    wcex.hIconSm = LoadIcon(wcex.hInstance, IDI_APPLICATION);

    RegisterClassEx(&wcex);

    HWND hWnd = CreateWindow(_T("Lab5Class"), _T("Lab 6 - Bilash Oleksii (IM-52)"), WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 850, 600, NULL, NULL, hInstance, NULL);

    if (!hWnd) return FALSE;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}