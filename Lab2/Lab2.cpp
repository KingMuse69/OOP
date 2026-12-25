#include <windows.h>
#include <tchar.h>
#include <vector>
#include "resource.h"
#include "module1.h"
#include "module2.h"
#include "shape.h"

TCHAR szResultText[256] = _T("Select 'Work' or 'Objects' menu item");
int currentShapeType = IDM_OBJ_RECT;

std::vector<Shape*> shapes;
bool isDrawing = false;
int startX = 0, startY = 0;
int currentX = 0, currentY = 0;

void ClearShapes() {
    for (size_t i = 0; i < shapes.size(); ++i) {
        delete shapes[i];
    }
    shapes.clear();
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        switch (wmId) {
        case IDM_ROBOTA1:
        {
            int val = 0;
            if (RunModule1(hWnd, val)) {
                _stprintf_s(szResultText, 256, _T("Task 1 result (Scrollbar): %d"), val);
                InvalidateRect(hWnd, NULL, TRUE);
            }
        }
        break;

        case IDM_ROBOTA2:
        {
            RunModule2(hWnd);
            _stprintf_s(szResultText, 256, _T("Task 2 completed (Two dialog windows)"));
            InvalidateRect(hWnd, NULL, TRUE);
        }
        break;

        case IDM_OBJ_POINT:
        case IDM_OBJ_LINE:
        case IDM_OBJ_RECT:
        case IDM_OBJ_ELLIPSE:
            currentShapeType = wmId;
            _stprintf_s(szResultText, 256, _T("Active tool changed"));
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

        TextOutW(hdc, 30, 30, szResultText, (int)_tcslen(szResultText));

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
    wcex.lpszClassName = _T("Lab1Class");
    wcex.hIconSm = LoadIcon(wcex.hInstance, IDI_APPLICATION);

    RegisterClassEx(&wcex);

    HWND hWnd = CreateWindow(_T("Lab1Class"), _T("Lab 2 - Bilash Oleksii (IM-52)"), WS_OVERLAPPEDWINDOW,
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
