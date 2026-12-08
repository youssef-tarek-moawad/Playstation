#pragma once

#define _CRT_SECURE_NO_WARNINGS
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

// BGI Colors
enum BgiColors {
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    BROWN = 6,
    LIGHTGRAY = 7,
    DARKGRAY = 8,
    LIGHTBLUE = 9,
    LIGHTGREEN = 10,
    LIGHTCYAN = 11,
    LIGHTRED = 12,
    LIGHTMAGENTA = 13,
    YELLOW = 14,
    WHITE = 15
};

// BGI Font constants
enum BgiFonts {
    DEFAULT_FONT = 0
};

enum BgiDirection {
    HORIZ_DIR = 0,
    VERT_DIR = 1
};

// WinBGIm compatible graphics & input functions
void initwindow(int width, int height, const char* title = "Windows BGI");
void closegraph();
void setbkcolor(int color);
void setcolor(int color);
void cleardevice();
void line(int x1, int y1, int x2, int y2);
void rectangle(int left, int top, int right, int bottom);
void circle(int x, int y, int radius);
void settextstyle(int font, int direction, int charsize);
void outtextxy(int x, int y, const char* text);

bool ismouseclick(int kind);
void getmouseclick(int kind, int& x, int& y);

int kbhit();
int getch();
void delay(int msec);
