#pragma once
#include <windows.h>
#include <vector>
#include <fstream>
#include <string>
#include "resource.h"

class Shape {
protected:
    int x1, y1, x2, y2;
public:
    Shape(int startX = 0, int startY = 0, int endX = 0, int endY = 0)
        : x1(startX), y1(startY), x2(endX), y2(endY) {
    }
    virtual ~Shape() {}
    virtual void Show(HDC hdc) = 0;
    virtual std::string GetInfo() = 0;
    void SetCoords(int startX, int startY, int endX, int endY) {
        x1 = startX; y1 = startY; x2 = endX; y2 = endY;
    }
};

class PointShape : public Shape {
public:
    PointShape(int x1 = 0, int y1 = 0) : Shape(x1, y1, x1, y1) {}
    void Show(HDC hdc) override { SetPixel(hdc, x1, y1, RGB(0, 0, 0)); }
    std::string GetInfo() override {
        return "Point: (" + std::to_string(x1) + ", " + std::to_string(y1) + ")";
    }
};

class LineShape : public Shape {
public:
    LineShape(int x1, int y1, int x2, int y2) : Shape(x1, y1, x2, y2) {}
    void Show(HDC hdc) override {
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOld = (HPEN)SelectObject(hdc, hPen);
        MoveToEx(hdc, x1, y1, NULL); LineTo(hdc, x2, y2);
        SelectObject(hdc, hOld); DeleteObject(hPen);
    }
    std::string GetInfo() override {
        return "Line: (" + std::to_string(x1) + "," + std::to_string(y1) + ") -> (" + std::to_string(x2) + "," + std::to_string(y2) + ")";
    }
};

class RectShape : public Shape {
public:
    RectShape(int x1, int y1, int x2, int y2) : Shape(x1, y1, x2, y2) {}
    void Show(HDC hdc) override {
        HBRUSH hBr = (HBRUSH)GetStockObject(WHITE_BRUSH);
        HBRUSH hOldBr = (HBRUSH)SelectObject(hdc, hBr);
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOld = (HPEN)SelectObject(hdc, hPen);
        Rectangle(hdc, x1, y1, x2, y2);
        SelectObject(hdc, hOld); SelectObject(hdc, hOldBr); DeleteObject(hPen);
    }
    std::string GetInfo() override {
        return "Rectangle: [" + std::to_string(x1) + "," + std::to_string(y1) + " - " + std::to_string(x2) + "," + std::to_string(y2) + "]";
    }
};

class EllipseShape : public Shape {
public:
    EllipseShape(int x1, int y1, int x2, int y2) : Shape(x1, y1, x2, y2) {}
    void Show(HDC hdc) override {
        HBRUSH hBr = (HBRUSH)GetStockObject(WHITE_BRUSH);
        HBRUSH hOldBr = (HBRUSH)SelectObject(hdc, hBr);
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOld = (HPEN)SelectObject(hdc, hPen);
        Ellipse(hdc, x1, y1, x2, y2);
        SelectObject(hdc, hOld); SelectObject(hdc, hOldBr); DeleteObject(hPen);
    }
    std::string GetInfo() override {
        return "Ellipse: [" + std::to_string(x1) + "," + std::to_string(y1) + " - " + std::to_string(x2) + "," + std::to_string(y2) + "]";
    }
};

class LineWithCirclesShape : public Shape {
private:
    LineShape line;
    EllipseShape startCircle;
    EllipseShape endCircle;
public:
    LineWithCirclesShape(int x1, int y1, int x2, int y2)
        : Shape(x1, y1, x2, y2), line(x1, y1, x2, y2),
        startCircle(x1 - 5, y1 - 5, x1 + 5, y1 + 5),
        endCircle(x2 - 5, y2 - 5, x2 + 5, y2 + 5) {
    }

    void Show(HDC hdc) override {
        line.Show(hdc); startCircle.Show(hdc); endCircle.Show(hdc);
    }
    std::string GetInfo() override {
        return "Line with Circles: (" + std::to_string(x1) + "," + std::to_string(y1) + ") -> (" + std::to_string(x2) + "," + std::to_string(y2) + ")";
    }
};

class CubeShape : public Shape {
public:
    CubeShape(int x1, int y1, int x2, int y2) : Shape(x1, y1, x2, y2) {}

    void Show(HDC hdc) override {
        int left = min(x1, x2), right = max(x1, x2);
        int top = min(y1, y2), bottom = max(y1, y2);
        int offX = (right - left) / 3, offY = (bottom - top) / 3;

        int fL = left, fT = top + offY, fR = right - offX, fB = bottom;
        int bL = left + offX, bT = top, bR = right, bB = bottom - offY;

        HBRUSH hOldBr = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOld = (HPEN)SelectObject(hdc, hPen);

        Rectangle(hdc, fL, fT, fR, fB);
        Rectangle(hdc, bL, bT, bR, bB);
        MoveToEx(hdc, fL, fT, NULL); LineTo(hdc, bL, bT);
        MoveToEx(hdc, fR, fT, NULL); LineTo(hdc, bR, bT);
        MoveToEx(hdc, fL, fB, NULL); LineTo(hdc, bL, bB);
        MoveToEx(hdc, fR, fB, NULL); LineTo(hdc, bR, bB);

        SelectObject(hdc, hOldBr); SelectObject(hdc, hOld); DeleteObject(hPen);
    }
    std::string GetInfo() override {
        return "Cube Frame: [" + std::to_string(x1) + "," + std::to_string(y1) + " - " + std::to_string(x2) + "," + std::to_string(y2) + "]";
    }
};

class MyEditor {
private:
    std::vector<Shape*> shapes;
    int currentShapeType;
    bool isDrawing;
    int startX, startY, currentX, currentY;

    MyEditor() : currentShapeType(IDM_OBJ_RECT), isDrawing(false), startX(0), startY(0), currentX(0), currentY(0) {}
    ~MyEditor() { Clear(); }
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

public:
    static MyEditor& GetInstance() {
        static MyEditor instance;
        return instance;
    }

    void SetTool(int toolId) { currentShapeType = toolId; }
    int GetTool() const { return currentShapeType; }

    void StartDraw(int x, int y) {
        isDrawing = true;
        startX = currentX = x;
        startY = currentY = y;
    }

    void UpdateDraw(int x, int y) {
        if (isDrawing) { currentX = x; currentY = y; }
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

            if (newShape) shapes.push_back(newShape);
        }
    }

    void DeleteLast() {
        if (!shapes.empty()) { delete shapes.back(); shapes.pop_back(); }
    }

    void Clear() {
        for (size_t i = 0; i < shapes.size(); ++i) delete shapes[i];
        shapes.clear();
    }

    void DrawAll(HDC hdc) {
        for (size_t i = 0; i < shapes.size(); ++i) shapes[i]->Show(hdc);
    }

    const std::vector<Shape*>& GetShapes() const { return shapes; }

    void SaveToFile(const wchar_t* filename) {
        std::ofstream file(filename);
        if (file.is_open()) {
            for (size_t i = 0; i < shapes.size(); ++i) {
                file << shapes[i]->GetInfo() << "\n";
            }
            file.close();
        }
    }

    bool IsDrawing() const { return isDrawing; }
    int GetStartX() const { return startX; }
    int GetStartY() const { return startY; }
    int GetCurrentX() const { return currentX; }
    int GetCurrentY() const { return currentY; }
};