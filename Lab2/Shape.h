#pragma once
#include <windows.h>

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
        SelectObject(hdc, SelectObject(hdc, hBrush));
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
        SelectObject(hdc, hBrush);
        DeleteObject(hPen);
    }
};
