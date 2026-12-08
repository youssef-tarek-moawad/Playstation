#include "framework.h"
#include <queue>
#include <cstring>

namespace {
    HWND g_hwnd = nullptr;
    HDC g_memDC = nullptr;
    HBITMAP g_memBmp = nullptr;
    HBITMAP g_oldBmp = nullptr;
    int g_width = 500;
    int g_height = 520;

    COLORREF g_fgColor = RGB(255, 255, 255);
    COLORREF g_bkColor = RGB(0, 0, 0);
    int g_charSize = 2;
    bool g_windowClosed = false;

    struct MouseClick {
        int x;
        int y;
    };

    std::queue<MouseClick> g_leftClicks;
    std::queue<int> g_keys;

    COLORREF bgiToColorRef(int color) {
        switch (color) {
            case BLACK:        return RGB(0, 0, 0);
            case BLUE:         return RGB(0, 0, 170);
            case GREEN:        return RGB(0, 170, 0);
            case CYAN:         return RGB(0, 170, 170);
            case RED:          return RGB(220, 40, 40);
            case MAGENTA:      return RGB(170, 0, 170);
            case BROWN:        return RGB(170, 85, 0);
            case LIGHTGRAY:    return RGB(170, 170, 170);
            case DARKGRAY:     return RGB(85, 85, 85);
            case LIGHTBLUE:    return RGB(85, 85, 255);
            case LIGHTGREEN:   return RGB(85, 255, 85);
            case LIGHTCYAN:    return RGB(85, 255, 255);
            case LIGHTRED:     return RGB(255, 85, 85);
            case LIGHTMAGENTA: return RGB(255, 85, 255);
            case YELLOW:       return RGB(255, 255, 85);
            case WHITE:        return RGB(255, 255, 255);
            default:           return RGB(255, 255, 255);
        }
    }

    void presentBuffer() {
        if (!g_hwnd || !g_memDC) return;
        HDC hdc = GetDC(g_hwnd);
        if (hdc) {
            BitBlt(hdc, 0, 0, g_width, g_height, g_memDC, 0, 0, SRCCOPY);
            ReleaseDC(g_hwnd, hdc);
        }
    }

    void pumpMessages() {
        MSG msg;
        while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_windowClosed = true;
                g_keys.push(27);
            }
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }

    LRESULT CALLBACK BgiWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
            case WM_PAINT: {
                PAINTSTRUCT ps;
                HDC hdc = BeginPaint(hwnd, &ps);
                if (g_memDC) {
                    BitBlt(hdc, 0, 0, g_width, g_height, g_memDC, 0, 0, SRCCOPY);
                }
                EndPaint(hwnd, &ps);
                return 0;
            }
            case WM_LBUTTONDOWN: {
                int x = (int)(short)LOWORD(lParam);
                int y = (int)(short)HIWORD(lParam);
                g_leftClicks.push({ x, y });
                return 0;
            }
            case WM_CHAR: {
                g_keys.push((int)wParam);
                return 0;
            }
            case WM_KEYDOWN: {
                if (wParam == VK_ESCAPE) {
                    g_keys.push(27);
                }
                return 0;
            }
            case WM_CLOSE: {
                g_windowClosed = true;
                g_keys.push(27);
                DestroyWindow(hwnd);
                return 0;
            }
            case WM_DESTROY: {
                PostQuitMessage(0);
                return 0;
            }
        }
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
}

void initwindow(int width, int height, const char* title) {
    g_width = width;
    g_height = height;
    g_windowClosed = false;

    HINSTANCE hInst = GetModuleHandleA(nullptr);
    const char* className = "WinBGImCompatClass";

    WNDCLASSA wc = {};
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = BgiWndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = className;
    RegisterClassA(&wc);

    RECT rect = { 0, 0, width, height };
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&rect, style, FALSE);

    g_hwnd = CreateWindowA(
        className,
        title ? title : "Windows BGI",
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rect.right - rect.left,
        rect.bottom - rect.top,
        nullptr, nullptr, hInst, nullptr
    );

    HDC screenDC = GetDC(g_hwnd);
    g_memDC = CreateCompatibleDC(screenDC);
    g_memBmp = CreateCompatibleBitmap(screenDC, width, height);
    g_oldBmp = (HBITMAP)SelectObject(g_memDC, g_memBmp);
    ReleaseDC(g_hwnd, screenDC);

    cleardevice();
    ShowWindow(g_hwnd, SW_SHOW);
    SetForegroundWindow(g_hwnd);
    BringWindowToTop(g_hwnd);
    UpdateWindow(g_hwnd);
    pumpMessages();
}

void closegraph() {
    if (g_memDC) {
        if (g_oldBmp) {
            SelectObject(g_memDC, g_oldBmp);
            g_oldBmp = nullptr;
        }
        if (g_memBmp) {
            DeleteObject(g_memBmp);
            g_memBmp = nullptr;
        }
        DeleteDC(g_memDC);
        g_memDC = nullptr;
    }
    if (g_hwnd && IsWindow(g_hwnd)) {
        DestroyWindow(g_hwnd);
    }
    g_hwnd = nullptr;
}

void setbkcolor(int color) {
    g_bkColor = bgiToColorRef(color);
}

void setcolor(int color) {
    g_fgColor = bgiToColorRef(color);
}

void cleardevice() {
    if (!g_memDC) return;
    RECT r = { 0, 0, g_width, g_height };
    HBRUSH brush = CreateSolidBrush(g_bkColor);
    FillRect(g_memDC, &r, brush);
    DeleteObject(brush);
    presentBuffer();
}

void line(int x1, int y1, int x2, int y2) {
    if (!g_memDC) return;
    HPEN pen = CreatePen(PS_SOLID, 2, g_fgColor);
    HGDIOBJ oldPen = SelectObject(g_memDC, pen);
    MoveToEx(g_memDC, x1, y1, nullptr);
    LineTo(g_memDC, x2, y2);
    SelectObject(g_memDC, oldPen);
    DeleteObject(pen);
    presentBuffer();
}

void rectangle(int left, int top, int right, int bottom) {
    if (!g_memDC) return;
    HPEN pen = CreatePen(PS_SOLID, 2, g_fgColor);
    HGDIOBJ oldPen = SelectObject(g_memDC, pen);
    HGDIOBJ oldBrush = SelectObject(g_memDC, GetStockObject(NULL_BRUSH));
    Rectangle(g_memDC, left, top, right, bottom);
    SelectObject(g_memDC, oldBrush);
    SelectObject(g_memDC, oldPen);
    DeleteObject(pen);
    presentBuffer();
}

void circle(int x, int y, int radius) {
    if (!g_memDC) return;
    HPEN pen = CreatePen(PS_SOLID, 2, g_fgColor);
    HGDIOBJ oldPen = SelectObject(g_memDC, pen);
    HGDIOBJ oldBrush = SelectObject(g_memDC, GetStockObject(NULL_BRUSH));
    Ellipse(g_memDC, x - radius, y - radius, x + radius, y + radius);
    SelectObject(g_memDC, oldBrush);
    SelectObject(g_memDC, oldPen);
    DeleteObject(pen);
    presentBuffer();
}

void settextstyle(int font, int direction, int charsize) {
    (void)font;
    (void)direction;
    g_charSize = (charsize > 0) ? charsize : 1;
}

void outtextxy(int x, int y, const char* text) {
    if (!g_memDC || !text) return;
    int fontSize = g_charSize * 12;
    HFONT font = CreateFontA(
        fontSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas"
    );
    HGDIOBJ oldFont = SelectObject(g_memDC, font);
    SetTextColor(g_memDC, g_fgColor);
    SetBkColor(g_memDC, g_bkColor);
    SetBkMode(g_memDC, OPAQUE);
    TextOutA(g_memDC, x, y, text, (int)std::strlen(text));
    SelectObject(g_memDC, oldFont);
    DeleteObject(font);
    presentBuffer();
}

bool ismouseclick(int kind) {
    pumpMessages();
    if (kind == WM_LBUTTONDOWN) {
        return !g_leftClicks.empty();
    }
    return false;
}

void getmouseclick(int kind, int& x, int& y) {
    pumpMessages();
    if (kind == WM_LBUTTONDOWN && !g_leftClicks.empty()) {
        MouseClick c = g_leftClicks.front();
        g_leftClicks.pop();
        x = c.x;
        y = c.y;
    } else {
        x = -1;
        y = -1;
    }
}

int kbhit() {
    pumpMessages();
    return g_keys.empty() ? 0 : 1;
}

int getch() {
    while (g_keys.empty() && !g_windowClosed) {
        pumpMessages();
        Sleep(10);
    }
    if (g_keys.empty()) return 27;
    int k = g_keys.front();
    g_keys.pop();
    return k;
}

void delay(int msec) {
    pumpMessages();
    Sleep((DWORD)msec);
    pumpMessages();
}
