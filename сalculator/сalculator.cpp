#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

HWND mA, mB, mC, buttonRun, buttonClear, mResult;
HFONT hFont;
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, LPWSTR, int nShow)
{
    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = L"MyWindow";
    RegisterClassEx(&wc);
    int W = 460, H = 380;
    int scrW = GetSystemMetrics(SM_CXSCREEN);
    int scrH = GetSystemMetrics(SM_CYSCREEN);
    HWND hwnd = CreateWindowEx(0, L"MyWindow",
        L"Решение квадратного уравнения",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        (scrW - W) / 2, (scrH - H) / 2, W, H,
        NULL, NULL, hInst, NULL);
    ShowWindow(hwnd, nShow);
    UpdateWindow(hwnd);
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);  }
    return (int)msg.wParam; }
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{   switch (msg)
    {   case WM_CREATE:
    {    hFont = CreateFont(16, 0, 0, 0, FW_NORMAL, 0, 0, 0,
            DEFAULT_CHARSET, 0, 0, 0, 0, L"Cascadia Code");

        int x = 25, y = 15;
        HWND tmp;
        tmp = CreateWindow(L"STATIC",
            L"Введите коэффициенты уравнения  ax\u00B2 + bx + c = 0",
            WS_VISIBLE | WS_CHILD | SS_CENTER,
            x, y, 400, 20, hwnd, NULL, NULL, NULL);
        SendMessage(tmp, WM_SETFONT, (WPARAM)hFont, TRUE);
        y += 35;
        tmp = CreateWindow(L"STATIC", L"a  =", WS_VISIBLE | WS_CHILD,
            x, y + 2, 30, 20, hwnd, NULL, NULL, NULL);
        SendMessage(tmp, WM_SETFONT, (WPARAM)hFont, TRUE);
        mA = CreateWindowEx(WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_VISIBLE | WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL,
            x + 35, y, 120, 24, hwnd, NULL, NULL, NULL);
        SendMessage(mA, WM_SETFONT, (WPARAM)hFont, TRUE);
        y += 32;
        tmp = CreateWindow(L"STATIC", L"b  =", WS_VISIBLE | WS_CHILD,
            x, y + 2, 30, 20, hwnd, NULL, NULL, NULL);
        SendMessage(tmp, WM_SETFONT, (WPARAM)hFont, TRUE);
        mB = CreateWindowEx(WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_VISIBLE | WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL,
            x + 35, y, 120, 24, hwnd, NULL, NULL, NULL);
        SendMessage(mB, WM_SETFONT, (WPARAM)hFont, TRUE);
        y += 32;
        tmp = CreateWindow(L"STATIC", L"c  =", WS_VISIBLE | WS_CHILD,
            x, y + 2, 30, 20, hwnd, NULL, NULL, NULL);
        SendMessage(tmp, WM_SETFONT, (WPARAM)hFont, TRUE);
        mC = CreateWindowEx(WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_VISIBLE | WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL,
            x + 35, y, 120, 24, hwnd, NULL, NULL, NULL);
        SendMessage(mC, WM_SETFONT, (WPARAM)hFont, TRUE);
        y += 40;
        buttonRun = CreateWindow(L"BUTTON", L"Решить",
            WS_VISIBLE | WS_CHILD | WS_TABSTOP | BS_PUSHBUTTON,
            x + 35, y, 100, 30, hwnd, (HMENU)1, NULL, NULL);
        SendMessage(buttonRun, WM_SETFONT, (WPARAM)hFont, TRUE);
        buttonClear = CreateWindow(L"BUTTON", L"Очистить",
            WS_VISIBLE | WS_CHILD | WS_TABSTOP | BS_PUSHBUTTON,
            x + 145, y, 100, 30, hwnd, (HMENU)2, NULL, NULL);
        SendMessage(buttonClear, WM_SETFONT, (WPARAM)hFont, TRUE);
        y += 45;
        CreateWindow(L"STATIC", L"", WS_VISIBLE | WS_CHILD | SS_ETCHEDHORZ,
            x, y, 400, 2, hwnd, NULL, NULL, NULL);
        y += 10;
        tmp = CreateWindow(L"STATIC", L"Результат:", WS_VISIBLE | WS_CHILD,
            x, y, 400, 18, hwnd, NULL, NULL, NULL);
        SendMessage(tmp, WM_SETFONT, (WPARAM)hFont, TRUE);
        y += 22;
        mResult = CreateWindow(L"STATIC", L" ", WS_VISIBLE | WS_CHILD | SS_LEFT,
            x, y, 400, 80, hwnd, NULL, NULL, NULL);
        SendMessage(mResult, WM_SETFONT, (WPARAM)hFont, TRUE);
        break;  }
    case WM_COMMAND:
    {    int id = LOWORD(wp);
        if (id == 1)
        {    wchar_t sA[64], sB[64], sC[64];
            GetWindowText(mA, sA, 64);
            GetWindowText(mB, sB, 64);
            GetWindowText(mC, sC, 64);
            if (wcslen(sA) == 0 || wcslen(sB) == 0 || wcslen(sC) == 0)
            {    SetWindowText(mResult, L"  Заполните все три поля!");
                break;  }
            for (int i = 0; sA[i]; i++) if (sA[i] == L',') sA[i] = L'.';
            for (int i = 0; sB[i]; i++) if (sB[i] == L',') sB[i] = L'.';
            for (int i = 0; sC[i]; i++) if (sC[i] == L',') sC[i] = L'.';
            wchar_t* endPtr;
            double a = wcstod(sA, &endPtr);
            if (*endPtr != L'\0') {
                SetWindowText(mResult, L"  Ошибка! Проверьте A!");
                break;  }
            double b = wcstod(sB, &endPtr);
            if (*endPtr != L'\0') {
                SetWindowText(mResult, L"  Ошибка! Проверьте B!");
                break;  }
            double c = wcstod(sC, &endPtr);
            if (*endPtr != L'\0') {
                SetWindowText(mResult, L"  Ошибка! Проверьте C!");
                break;  }
            wchar_t result[512] = L"";
            if (a == 0)
            {    if (b == 0) {
                    if (c == 0)
                        wcscpy(result, L"  x - может принять любое значение");
                    else
                        swprintf(result, 512, L" Решение невозможно!\n с = %.4g = 0", c);   }
                else {
                    double x = -c / b;
                    swprintf(result, 512, L"  a = 0\n Это линейное уравнение!\n  x = %.6g", x); }
                SetWindowText(mResult, result);
                break;  }
            double D = b * b - 4 * a * c;
            if (D > 0)
            {    double x₁ = (-b + sqrt(D)) / (2 * a);
                double x₂ = (-b - sqrt(D)) / (2 * a);
                swprintf(result, 512,
                    L" Уравнение: %.6gx\u00B2 + (%.6g)x + (%.6g) = 0\n D = %.6g > 0\n x₁ = %.6g\n x₂ = %.6g",
                    a, b, c, D, x₁, x₂);    }
            else if (D == 0)
            {    double x = -b / (2 * a);
                swprintf(result, 512,
                    L" Уравнение: %.6gx\u00B2 + (%.6g)x + (%.6g) = 0\n D = 0\n x = %.6g - Кратный корень",
                    a, b, c, x);    }
            else
            {    swprintf(result, 512,
                    L" Уравнение: %.6gx\u00B2 + (%.6g)x + (%.6g) = 0\n D = %.6g < 0\n Действительных корней нет",
                    a, b, c, D);    }   
            SetWindowText(mResult, result); }
        else if (id == 2)
        {    SetWindowText(mA, L"");
            SetWindowText(mB, L"");
            SetWindowText(mC, L"");
            SetWindowText(mResult, L"");
            SetFocus(mA);   }
        break;  }
    case WM_DESTROY:
        DeleteObject(hFont);
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hwnd, msg, wp, lp);    }
    return 0;   }