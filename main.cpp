#define UNICODE
#define _UNICODE
#include <windows.h>
#include <string>

static HWND g_status = nullptr;
static HWND g_hint = nullptr;
static bool g_aimMode = false;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        g_status = CreateWindowW(L"STATIC", L"MODE: OFF",
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            30, 105, 420, 42, hwnd, nullptr, nullptr, nullptr);
        g_hint = CreateWindowW(L"STATIC",
            L"คลิกขวาค้างบนหน้าต่างนี้ = เปิดโหมดฝึกเล็ง | ปล่อย = ปิด",
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            25, 165, 430, 36, hwnd, nullptr, nullptr, nullptr);
        SetTimer(hwnd, 1, 30, nullptr);
        return 0;

    case WM_TIMER: {
        // Safe practice indicator only: no game memory access, target detection,
        // camera control, or automated aiming.
        bool held = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
        if (held != g_aimMode) {
            g_aimMode = held;
            SetWindowTextW(g_status, g_aimMode ? L"MODE: PRACTICE ON" : L"MODE: OFF");
            InvalidateRect(hwnd, nullptr, TRUE);
        }
        return 0;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT r; GetClientRect(hwnd, &r);
        HBRUSH bg = CreateSolidBrush(RGB(15, 15, 24));
        FillRect(hdc, &r, bg);
        DeleteObject(bg);

        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(65, 220, 255));
        HFONT titleFont = CreateFontW(30, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        HFONT old = (HFONT)SelectObject(hdc, titleFont);
        RECT title = { 20, 25, 460, 75 };
        DrawTextW(hdc, L"SAMP RGB PRACTICE TOOL", -1, &title, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SelectObject(hdc, old);
        DeleteObject(titleFont);

        HPEN pen = CreatePen(PS_SOLID, 3, g_aimMode ? RGB(170, 80, 255) : RGB(40, 150, 190));
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        MoveToEx(hdc, 25, 85, nullptr); LineTo(hdc, 455, 85);
        SelectObject(hdc, oldPen); DeleteObject(pen);

        SetTextColor(hdc, g_aimMode ? RGB(100, 255, 160) : RGB(180, 180, 195));
        RECT foot = { 20, 220, 460, 270 };
        DrawTextW(hdc, L"SA-MP 0.3.7  |  RGB DARK THEME", -1, &foot, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        KillTimer(hwnd, 1);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    const wchar_t CLASS_NAME[] = L"SampRgbPracticeWindow";
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(15, 15, 24));
    if (!RegisterClassW(&wc)) return 1;

    HWND hwnd = CreateWindowExW(0, CLASS_NAME, L"SAMP RGB Practice Tool",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 490, 320,
        nullptr, nullptr, instance, nullptr);
    if (!hwnd) return 1;

    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
