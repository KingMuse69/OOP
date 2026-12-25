#include <windows.h>
#include <tchar.h>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

struct Lab6Params {
    int nPoint;
    int xMin;
    int xMax;
    int yMin;
    int yMax;
};

struct PointPair {
    int x;
    int y;
};

static std::vector<PointPair> g_points;

static void WritePointsToClipboard(const std::vector<PointPair>& pts) {
    std::string text;
    for (size_t i = 0; i < pts.size(); ++i) {
        text += std::to_string(pts[i].x) + " " + std::to_string(pts[i].y) + "\r\n";
    }
    if (!OpenClipboard(NULL)) return;
    EmptyClipboard();
    size_t len = text.size() + 1;
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, len);
    if (hMem) {
        void* pDst = GlobalLock(hMem);
        memcpy(pDst, text.c_str(), len);
        GlobalUnlock(hMem);
        SetClipboardData(CF_TEXT, hMem);
    }
    CloseClipboard();
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        srand((unsigned int)time(NULL));
        break;

    case WM_COPYDATA: {
        COPYDATASTRUCT* pcds = (COPYDATASTRUCT*)lParam;
        if (pcds && pcds->dwData == 1 && pcds->cbData == sizeof(Lab6Params)) {
            Lab6Params p = *(Lab6Params*)pcds->lpData;
            g_points.clear();
            int dx = (p.xMax - p.xMin) + 1;
            int dy = (p.yMax - p.yMin) + 1;
            for (int i = 0; i < p.nPoint; ++i) {
                int rx = p.xMin + (dx > 0 ? rand() % dx : 0);
                int ry = p.yMin + (dy > 0 ? rand() % dy : 0);
                g_points.push_back({ rx, ry });
            }
            WritePointsToClipboard(g_points);
            InvalidateRect(hWnd, NULL, TRUE);
        }
        return TRUE;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        TextOutA(hdc, 20, 20, "Generated (x, y) pairs and copied to Clipboard:", 48);
        int yPos = 50;
        for (size_t i = 0; i < g_points.size(); ++i) {
            std::string line = "#" + std::to_string(i + 1) + ": (" +
                std::to_string(g_points[i].x) + ", " + std::to_string(g_points[i].y) + ")";
            TextOutA(hdc, 20, yPos, line.c_str(), (int)line.size());
            yPos += 20;
        }
        EndPaint(hWnd, &ps);
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, msg, wParam, lParam);
    }
    return 0;
}

int APIENTRY _tWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE, _In_ LPTSTR, _In_ int nCmdShow) {
    WNDCLASSEX wc = { sizeof(WNDCLASSEX), CS_HREDRAW | CS_VREDRAW, WndProc, 0, 0, hInstance,
        LoadIcon(NULL, IDI_APPLICATION), LoadCursor(NULL, IDC_ARROW), (HBRUSH)(COLOR_WINDOW + 1),
        NULL, _T("Object2Class"), LoadIcon(NULL, IDI_APPLICATION) };
    RegisterClassEx(&wc);
    HWND hWnd = CreateWindow(_T("Object2Class"), _T("Object2 - Points Generator"),
        WS_OVERLAPPEDWINDOW, 100, 120, 420, 360, NULL, NULL, hInstance, NULL);
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
