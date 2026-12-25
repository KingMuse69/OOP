#pragma once
#include <windows.h>

struct Lab6Params {
    int nPoint;
    int xMin;
    int xMax;
    int yMin;
    int yMax;
};

void RunLab6Manager(HINSTANCE hInst, HWND hParent);
void CleanupLab6Processes();
