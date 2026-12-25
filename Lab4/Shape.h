#pragma once
#include <windows.h>
#include <vector>

class Shape {
protected:
    int x1, y1, x2, y2;
public:
    Shape(int startX = 0, int startY = 0, int endX = 0, int endY = 0)
        : x1(startX), y1(startY), x2(endX), y2(endY) {
    }
    virtual ~Shape() {}
    virtual void Show(HDC hdc) = 0;
    void SetCoords(int startX, int startY, int endX, int endY) {
        x1 = startX; y1 = startY; x2 = endX; y2 = endY;
    }
};

class PointShape : public Shape {
public:
    PointShape(int x1 = 0, int y1 = 0) : Shape(x1, y1, x1, y1) {}
    void Show(HDC hdc) override {
        SetPixel(hdc, x1, y1, RGB(0, 0, 0));
    }
};

class LineShape : public Shape {
public:
    LineShape(int x1, int y1, int x2, int y2) : Shape(x1, y1, x2, y2) {}
    void Show(HDC hdc) override {
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        MoveToEx(hdc, x1, y1, NULL);
        LineTo(hdc, x2, y2);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
};

class RectShape : public Shape {
public:
    RectShape(int x1, int y1, int x2, int y2) : Shape(x1, y1, x2, y2) {}
    void Show(HDC hdc) override {
        HBRUSH hBrush = (HBRUSH)GetStockObject(WHITE_BRUSH);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        Rectangle(hdc, x1, y1, x2, y2);
        SelectObject(hdc, hOldPen);
        SelectObject(hdc, hOldBrush);
        DeleteObject(hPen);
    }
};

class EllipseShape : public Shape {
public:
    EllipseShape(int x1, int y1, int x2, int y2) : Shape(x1, y1, x2, y2) {}
    void Show(HDC hdc) override {
        HBRUSH hBrush = (HBRUSH)GetStockObject(WHITE_BRUSH);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        Ellipse(hdc, x1, y1, x2, y2);
        SelectObject(hdc, hOldPen);
        SelectObject(hdc, hOldBrush);
        DeleteObject(hPen);
    }
};

class LineWithCirclesShape : public Shape {
private:
    LineShape line;
    EllipseShape startCircle;
    EllipseShape endCircle;
public:
    LineWithCirclesShape(int startX, int startY, int endX, int endY)
        : Shape(startX, startY, endX, endY),
        line(startX, startY, endX, endY),
        startCircle(startX - 5, startY - 5, startX + 5, startY + 5),
        endCircle(endX - 5, endY - 5, endX + 5, endY + 5) {
    }

    void Show(HDC hdc) override {
        line.Show(hdc);
        startCircle.Show(hdc);
        endCircle.Show(hdc);
    }
};

class CubeShape : public Shape {
public:
    CubeShape(int x1, int y1, int x2, int y2) : Shape(x1, y1, x2, y2) {}

    void Show(HDC hdc) override {
        int left = min(x1, x2);
        int right = max(x1, x2);
        int top = min(y1, y2);
        int bottom = max(y1, y2);

        int width = right - left;
        int height = bottom - top;

        int offsetX = width / 3;
        int offsetY = height / 3;

        int fLeft = left;
        int fTop = top + offsetY;
        int fRight = right - offsetX;
        int fBottom = bottom;

        int bLeft = left + offsetX;
        int bTop = top;
        int bRight = right;
        int bBottom = bottom - offsetY;

        HBRUSH hBrush = (HBRUSH)GetStockObject(WHITE_BRUSH);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

        Rectangle(hdc, fLeft, fTop, fRight, fBottom);
        Rectangle(hdc, bLeft, bTop, bRight, bBottom);

        MoveToEx(hdc, fLeft, fTop, NULL);       LineTo(hdc, bLeft, bTop);
        MoveToEx(hdc, fRight, fTop, NULL);      LineTo(hdc, bRight, bTop);
        MoveToEx(hdc, fLeft, fBottom, NULL);    LineTo(hdc, bLeft, bBottom);
        MoveToEx(hdc, fRight, fBottom, NULL);   LineTo(hdc, bRight, bBottom);

        SelectObject(hdc, hOldBrush);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
};

class MyEditor {
private:
    std::vector<Shape*> shapes;
    int currentShapeType;
    bool isDrawing;
    int startX, startY;
    int currentX, currentY;
public:
    MyEditor() : currentShapeType(IDM_OBJ_RECT), isDrawing(false), startX(0), startY(0), currentX(0), currentY(0) {}

    ~MyEditor() {
        Clear();
    }

    void SetTool(int toolId) {
        currentShapeType = toolId;
    }

    int GetTool() const {
        return currentShapeType;
    }

    void StartDraw(int x, int y) {
        isDrawing = true;
        startX = x;
        startY = y;
        currentX = x;
        currentY = y;
    }

    void UpdateDraw(int x, int y) {
        if (isDrawing) {
            currentX = x;
            currentY = y;
        }
    }

    void EndDraw(int x, int y) {
        if (isDrawing) {
            isDrawing = false;
            Shape* newShape = nullptr;

            if (currentShapeType == IDM_OBJ_POINT) newShape = new PointShape(startX, startY);
            else if (currentShapeType == IDM_OBJ_LINE) newShape = new LineShape(startX, startY, x, y);
            else if (currentShapeType == IDM_OBJ_RECT) newShape = new RectShape(startX, startY, x, y);
            else if (currentShapeType == IDM_OBJ_ELLIPSE) newShape = new EllipseShape(startX, startY, x, y);
            else if (currentShapeType == IDM_OBJ_LINECIRCLE) newShape = new LineWithCirclesShape(startX, startY, x, y);
            else if (currentShapeType == IDM_OBJ_CUBE) newShape = new CubeShape(startX, startY, x, y);

            if (newShape) {
                shapes.push_back(newShape);
            }
        }
    }

    void DeleteLast() {
        if (!shapes.empty()) {
            delete shapes.back();
            shapes.pop_back();
        }
    }

    void Clear() {
        for (size_t i = 0; i < shapes.size(); ++i) {
            delete shapes[i];
        }
        shapes.clear();
    }

    void DrawAll(HDC hdc) {
        for (size_t i = 0; i < shapes.size(); ++i) {
            shapes[i]->Show(hdc);
        }
    }

    bool IsDrawing() const {
        return isDrawing;
    }

    int GetStartX() const { return startX; }
    int GetStartY() const { return startY; }
    int GetCurrentX() const { return currentX; }
    int GetCurrentY() const { return currentY; }
};

static MyEditor editor;
;