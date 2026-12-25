#include <windows.h>
#include <commctrl.h>
#include <tchar.h>
#include <vector>
#include "resource.h"
#include "module1.h"
#include "module2.h"
#include "shape.h"

#pragma comment(lib, "comctl32.lib")

TCHAR szResultText[256] = _T("Select tool via Toolbar or Menu");
int currentShapeType = IDM_OBJ_RECT;

std::vector<Shape*> shapes;
bool isDrawing = false;
int startX = 0, startY = 0;
int currentX = 0, currentY = 0;
HWND hToolbar = NULL;

void ClearShapes() {
    for (size_t i = 0; i < shapes.size(); ++i) {
        delete shapes[i];
    }
    shapes.clear();
}

HWND CreateMyToolbar(HWND hWndParent) {
    TBADDBITMAP tbab;
    TBBUTTON tbb[5];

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

    tbb[4].iBitmap = STD_DELETE;
    tbb[4].idCommand = IDM_EDIT_CLEAR;
    tbb[4].fsState = TBSTATE_ENABLED;
    tbb[4].fsStyle = TBSTYLE_BUTTON;
    tbb[4].iString = (INT_PTR)_T("Clear");

    SendMessage(hTB, TB_ADDBUTTONS, (WPARAM)5, (LPARAM)&tbb);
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
            currentShapeType = wmId;
            _stprintf_s(szResultText, 256, _T("Active tool changed via Toolbar/Menu"));
            InvalidateRect(hWnd, NULL, TRUE);
            break;

        case IDM_EDIT_CLEAR:
            ClearShapes();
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
        if (wParam == VK_DELETE && !shapes.empty()) {
            delete shapes.back();
            shapes.pop_back();
            _stprintf_s(szResultText, 256, _T("Last shape deleted"));
            InvalidateRect(hWnd, NULL, TRUE);
        }
        else if (wParam == 'C' && GetKeyState(VK_CONTROL) < 0) {
            ClearShapes();
            _stprintf_s(szResultText, 256, _T("Canvas cleared"));
            InvalidateRect(hWnd, NULL, TRUE);
        }
    }
    break;

    case WM_LBUTTONDOWN:
    {
        isDrawing = true;
        startX = LOWORD(lParam);
        startY = HIWORD(lParam);
        currentX = startX;
        currentY = startY;
    }
    break;

    case WM_MOUSEMOVE:
    {
        if (isDrawing) {
            currentX = LOWORD(lParam);
            currentY = HIWORD(lParam);
            InvalidateRect(hWnd, NULL, TRUE);
        }
    }
    break;

    case WM_LBUTTONUP:
    {
        if (isDrawing) {
            isDrawing = false;
            int endX = LOWORD(lParam);
            int endY = HIWORD(lParam);

            Shape* newShape = nullptr;
            if (currentShapeType == IDM_OBJ_POINT) newShape = new PointShape(startX, startY);
            else if (currentShapeType == IDM_OBJ_LINE) newShape = new LineShape(startX, startY, endX, endY);
            else if (currentShapeType == IDM_OBJ_RECT) newShape = new RectShape(startX, startY, endX, endY);
            else if (currentShapeType == IDM_OBJ_ELLIPSE) newShape = new EllipseShape(startX, startY, endX, endY);

            if (newShape) {
                shapes.push_back(newShape);
            }
            InvalidateRect(hWnd, NULL, TRUE);
        }
    }
    break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        TextOutW(hdc, 30, 50, szResultText, (int)_tcslen(szResultText));

        for (size_t i = 0; i < shapes.size(); ++i) {
            shapes[i]->Show(hdc);
        }

        if (isDrawing) {
            HPEN hDashPen = CreatePen(PS_DASH, 1, RGB(128, 128, 128));
            HPEN hOldPen = (HPEN)SelectObject(hdc, hDashPen);
            HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

            if (currentShapeType == IDM_OBJ_LINE) {
                MoveToEx(hdc, startX, startY, NULL);
                LineTo(hdc, currentX, currentY);
            }
            else if (currentShapeType == IDM_OBJ_RECT) {
                Rectangle(hdc, startX, startY, currentX, currentY);
            }
            else if (currentShapeType == IDM_OBJ_ELLIPSE) {
                Ellipse(hdc, startX, startY, currentX, currentY);
            }

            SelectObject(hdc, hOldBrush);
            SelectObject(hdc, hOldPen);
            DeleteObject(hDashPen);
        }

        EndPaint(hWnd, &ps);
    }
    break;

    case WM_DESTROY:
        ClearShapes();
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
    wcex.lpszClassName = _T("Lab3Class");
    wcex.hIconSm = LoadIcon(wcex.hInstance, IDI_APPLICATION);

    RegisterClassEx(&wcex);

    HWND hWnd = CreateWindow(_T("Lab3Class"), _T("Lab 3 - Bilash Oleksii (IM-52)"), WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 700, 500, NULL, NULL, hInstance, NULL);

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
