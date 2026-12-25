#include <windows.h>
#include <commctrl.h>
#include <tchar.h>
#include "resource.h"
#include "module1.h"
#include "module2.h"
#include "shape.h"

#pragma comment(lib, "comctl32.lib")

TCHAR szResultText[256] = _T("Select tool via Toolbar or Menu (Lab 4)");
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

    tbb[0].iBitmap = STD_FILENEW;
    tbb[0].idCommand = IDM_OBJ_POINT;
    tbb[0].fsState = TBSTATE_ENABLED;
    tbb[0].fsStyle = TBSTYLE_BUTTON;
    tbb[0].iString = (INT_PTR)_T("Point");

    tbb[1].iBitmap = STD_FILEOPEN;
    tbb[1].idCommand = IDM_OBJ_LINE;
    tbb[1].fsState = TBSTATE_ENABLED;
    tbb[1].fsStyle = TBSTYLE_BUTTON;
    tbb[1].iString = (INT_PTR)_T("Line");

    tbb[2].iBitmap = STD_FILESAVE;
    tbb[2].idCommand = IDM_OBJ_RECT;
    tbb[2].fsState = TBSTATE_ENABLED;
    tbb[2].fsStyle = TBSTYLE_BUTTON;
    tbb[2].iString = (INT_PTR)_T("Rectangle");

    tbb[3].iBitmap = STD_PRINT;
    tbb[3].idCommand = IDM_OBJ_ELLIPSE;
    tbb[3].fsState = TBSTATE_ENABLED;
    tbb[3].fsStyle = TBSTYLE_BUTTON;
    tbb[3].iString = (INT_PTR)_T("Ellipse");

    tbb[4].iBitmap = STD_FIND;
    tbb[4].idCommand = IDM_OBJ_LINECIRCLE;
    tbb[4].fsState = TBSTATE_ENABLED;
    tbb[4].fsStyle = TBSTYLE_BUTTON;
    tbb[4].iString = (INT_PTR)_T("Line+Circ");

    tbb[5].iBitmap = STD_REPLACE;
    tbb[5].idCommand = IDM_OBJ_CUBE;
    tbb[5].fsState = TBSTATE_ENABLED;
    tbb[5].fsStyle = TBSTYLE_BUTTON;
    tbb[5].iString = (INT_PTR)_T("Cube");

    tbb[6].iBitmap = STD_DELETE;
    tbb[6].idCommand = IDM_EDIT_CLEAR;
    tbb[6].fsState = TBSTATE_ENABLED;
    tbb[6].fsStyle = TBSTYLE_BUTTON;
    tbb[6].iString = (INT_PTR)_T("Clear");

    SendMessage(hTB, TB_ADDBUTTONS, (WPARAM)7, (LPARAM)&tbb);
    return hTB;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
    {
        INITCOMMONCONTROLSEX icex;
        icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
        icex.dwICC = ICC_COOL_CLASSES | ICC_BAR_CLASSES;
        InitCommonControlsEx(&icex);

        hToolbar = CreateMyToolbar(hWnd);
    }
    break;

    case WM_SIZE:
    {
        SendMessage(hToolbar, TB_AUTOSIZE, 0, 0);
    }
    break;

    case WM_NOTIFY:
    {
        NMHDR* pnm = (NMHDR*)lParam;
        if (pnm->code == TTN_GETDISPINFO) {
            TOOLTIPTEXT* pttt = (TOOLTIPTEXT*)lParam;
            switch (pttt->hdr.idFrom) {
            case IDM_OBJ_POINT: _tcscpy_s(pttt->szText, _T("Draw a Point")); break;
            case IDM_OBJ_LINE: _tcscpy_s(pttt->szText, _T("Draw a Line")); break;
            case IDM_OBJ_RECT: _tcscpy_s(pttt->szText, _T("Draw a Rectangle")); break;
            case IDM_OBJ_ELLIPSE: _tcscpy_s(pttt->szText, _T("Draw an Ellipse")); break;
            case IDM_OBJ_LINECIRCLE: _tcscpy_s(pttt->szText, _T("Draw Line with Circles")); break;
            case IDM_OBJ_CUBE: _tcscpy_s(pttt->szText, _T("Draw Cube Frame")); break;
            case IDM_EDIT_CLEAR: _tcscpy_s(pttt->szText, _T("Clear Canvas")); break;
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
        {
            RunModule2(hWnd);
            _stprintf_s(szResultText, 256, _T("Task 2 completed"));
            InvalidateRect(hWnd, NULL, TRUE);
        }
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
            _stprintf_s(szResultText, 256, _T("Canvas cleared"));
            InvalidateRect(hWnd, NULL, TRUE);
            break;

        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;

    case WM_KEYDOWN:
    {
        if (wParam == VK_DELETE) {
            editor.DeleteLast();
            _stprintf_s(szResultText, 256, _T("Last shape deleted"));
            InvalidateRect(hWnd, NULL, TRUE);
        }
        else if (wParam == 'C' && GetKeyState(VK_CONTROL) < 0) {
            editor.Clear();
            _stprintf_s(szResultText, 256, _T("Canvas cleared"));
            InvalidateRect(hWnd, NULL, TRUE);
        }
    }
    break;

    case WM_LBUTTONDOWN:
    {
        editor.StartDraw(LOWORD(lParam), HIWORD(lParam));
    }
    break;

    case WM_MOUSEMOVE:
    {
        if (editor.IsDrawing()) {
            editor.UpdateDraw(LOWORD(lParam), HIWORD(lParam));
            InvalidateRect(hWnd, NULL, TRUE);
        }
    }
    break;

    case WM_LBUTTONUP:
    {
        if (editor.IsDrawing()) {
            editor.EndDraw(LOWORD(lParam), HIWORD(lParam));
            InvalidateRect(hWnd, NULL, TRUE);
        }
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

            int sX = editor.GetStartX();
            int sY = editor.GetStartY();
            int cX = editor.GetCurrentX();
            int cY = editor.GetCurrentY();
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
        editor.Clear();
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
    wcex.lpszClassName = _T("Lab4Class");
    wcex.hIconSm = LoadIcon(wcex.hInstance, IDI_APPLICATION);

    RegisterClassEx(&wcex);

    HWND hWnd = CreateWindow(_T("Lab4Class"), _T("Lab 4 - Bilash Oleksii (IM-52)"), WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 800, 600, NULL, NULL, hInstance, NULL);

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

