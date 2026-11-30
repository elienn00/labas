
#include <windows.h>
#include <iostream>

using std::cin;
using std::cout;

const int SCREEN_WIDTH = 100;
const int SCREEN_HEIGHT = 100;
const int MAX_RECTANGLES = 100;
const int SCALE = 6;

struct RectData {
    int x;
    int y;
    int width;
    int height;
};

RectData rectangles[MAX_RECTANGLES];
int amount = 0;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg,
                            WPARAM wParam, LPARAM lParam) {
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        HBRUSH background = CreateSolidBrush(RGB(25, 28, 40));
        FillRect(hdc, &ps.rcPaint, background);
        DeleteObject(background);

        HPEN pen = CreatePen(PS_SOLID, 2, RGB(100, 200, 255));
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);

        HBRUSH oldBrush = (HBRUSH)SelectObject(
            hdc, GetStockObject(HOLLOW_BRUSH)
        );

        for (int i = 0; i < amount; ++i) {
            Rectangle(
                hdc,
                50 + rectangles[i].x * SCALE,
                50 + rectangles[i].y * SCALE,
                50 + (rectangles[i].x + rectangles[i].width) * SCALE,
                50 + (rectangles[i].y + rectangles[i].height) * SCALE
            );
        }

        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);

        DeleteObject(pen);

        EndPaint(hwnd, &ps);
        return 0;
    }

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int main() {
    cout << "Enter the amount of rectangles (max is 100): ";
    cin >> amount;

    if (amount < 1 || amount > MAX_RECTANGLES) {
        cout << "Invalid number of rectangles.\n";
        return 1;
    }

    for (int i = 0; i < amount; ++i) {
        while (true) {
            cout << "Rectangle " << i + 1
                 << " (x y width height): ";

            cin >> rectangles[i].x
                >> rectangles[i].y
                >> rectangles[i].width
                >> rectangles[i].height;

            if (rectangles[i].x >= 0 &&
                rectangles[i].y >= 0 &&
                rectangles[i].width > 0 &&
                rectangles[i].height > 0 &&
                rectangles[i].x + rectangles[i].width <= SCREEN_WIDTH &&
                rectangles[i].y + rectangles[i].height <= SCREEN_HEIGHT) {
                break;
            }

            cout << "Invalid rectangle values. Try again.\n";
        }
    }

    const char CLASS_NAME[] = "RectangleWindow";

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0,
        CLASS_NAME,
        "Rectangle Visualizer",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        750, 750,
        NULL, NULL,
        GetModuleHandle(NULL),
        NULL
    );

    if (hwnd == NULL) {
        cout << "Window creation failed.\n";
        return 1;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg = {};

    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
