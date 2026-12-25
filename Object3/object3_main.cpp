#include <windows.h>
#include <tchar.h>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

struct PointPair {
    int x;
    int y;
};

static std::vector<PointPair> g_plotPts;

static void ReadPointsFromClipboard(std::vector<PointPair>& pts) {
    pts.clear();
    if (!OpenClipboard(NULL)) return;
    HANDLE hData = GetClipboardData(CF_TEXT);
    if (hData) {
        const char* pszText = (const char*)GlobalLock(hData);
        if (pszText) {
            std::istringstream iss(pszText);
            int x, y;
            while (iss >> x >> y) {
                pts.push_back({ x, y });
            }
            GlobalUnlock(hData);
        }
    }
    CloseClipboard();
    std::sort(pts.begin(), pts.end(), [](const PointPair& a, const PointPair& b) {
        return a.x < b.x;
        });
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_APP + 1:
        ReadPointsFromClipboard(g_plotPts);
        InvalidateRect(hWnd, NULL, TRUE);
        break;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        RECT rc;
        GetClientRect(hWnd, &rc);

        int marginL = 60, marginR = 30, marginT = 30, marginB = 50;
        int originX = marginL;
        int originY = rc.bottom - marginB;
        int plotW = max(50, (int)rc.right - marginL - marginR);
        int plotH = max(50, (int)rc.bottom - marginT - marginB);

        MoveToEx(hdc, originX, marginT, NULL); LineTo(hdc, originX, originY);
        MoveToEx(hdc, originX, originY, NULL); LineTo(hdc, rc.right - marginR, originY);

        if (!g_plotPts.empty()) {
            int minX = g_plotPts.front().x, maxX = g_plotPts.back().x;
            int minY = g_plotPts.front().y, maxY = g_plotPts.front().y;
            for (const auto& pt : g_plotPts) {
                if (pt.y < minY) minY = pt.y;
                if (pt.y > maxY) maxY = pt.y;
            }
            if (maxX == minX) maxX = minX + 1;
            if (maxY == minY) maxY = minY + 1;

            std::string sxMin = std::to_string(minX), sxMax = std::to_string(maxX);
            std::string syMin = std::to_string(minY), syMax = std::to_string(maxY);
            TextOutA(hdc, originX, originY + 8, sxMin.c_str(), (int)sxMin.size());
            TextOutA(hdc, originX + plotW - 20, originY + 8, sxMax.c_str(), (int)sxMax.size());
            TextOutA(hdc, 10, originY - 12, syMin.c_str(), (int)syMin.size());
            TextOutA(hdc, 10, marginT, syMax.c_str(), (int)syMax.size());

            HPEN hPen = CreatePen(PS_SOLID, 2, RGB(0, 80, 200));
            HPEN hOld = (HPEN)SelectObject(hdc, hPen);

            for (size_t i = 0; i < g_plotPts.size(); ++i) {
                int px = originX + (int)((double)(g_plotPts[i].x - minX) / (maxX - minX) * plotW);
                int py = originY - (int)((double)(g_plotPts[i].y - minY) / (maxY - minY) * plotH);
                if (i == 0) MoveToEx(hdc, px, py, NULL);
                else LineTo(hdc, px, py);

                Ellipse(hdc, px - 3, py - 3, px + 3, py + 3);
                std::string lbl = "(" + std::to_string(g_plotPts[i].x) + "," + std::to_string(g_plotPts[i].y) + ")";
                TextOutA(hdc, px + 4, py - 14, lbl.c_str(), (int)lbl.size());
            }

            SelectObject(hdc, hOld);
            DeleteObject(hPen);
        }
        else {
            TextOutA(hdc, originX + 10, originY - 30, "Waiting for Clipboard data...", 29);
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
        NULL, _T("Object3Class"), LoadIcon(NULL, IDI_APPLICATION) };
    RegisterClassEx(&wc);
    HWND hWnd = CreateWindow(_T("Object3Class"), _T("Object3 - Plot Viewer"),
        WS_OVERLAPPEDWINDOW, 540, 120, 500, 420, NULL, NULL, hInstance, NULL);
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
