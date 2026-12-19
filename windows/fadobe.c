/*
 * FAdobe v2.0.1 - Windows Native Utility (Win32 C)
 * Global Ctrl+Shift+X converter: Persian Yeh (U+06CC) <-> Arabic Yeh (U+064A)
 *
 * Build (MinGW-w64):
 *   windres resource.rc -O coff -o resource.o
 *   gcc -O2 -Wall -Wextra -mwindows -municode -o fadobe-windows.exe fadobe.c resource.o
 */

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <shellapi.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define IDI_APPICON       101
#define ID_HOTKEY_CONVERT 1
#define WM_TRAYICON       (WM_APP + 1)
#define ID_TRAY_TOGGLE    1001
#define ID_TRAY_ABOUT     1002
#define ID_TRAY_EXIT      1003

#define PERSIAN_YEH ((wchar_t)0x06CC)
#define ARABIC_YEH  ((wchar_t)0x064A)

static const wchar_t *CLASS_NAME = L"FAdobeHiddenWindowClass";
static NOTIFYICONDATAW g_nid;
static bool g_enabled = true;

static void send_ctrl_key(WORD vk) {
    INPUT inputs[4];
    ZeroMemory(inputs, sizeof(inputs));

    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_CONTROL;

    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = vk;

    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = vk;
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;

    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_CONTROL;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;

    SendInput(4, inputs, sizeof(INPUT));
}

static void release_modifier_keys(void) {
    INPUT inputs[6];
    int count = 0;
    WORD keys[] = { VK_LSHIFT, VK_RSHIFT, VK_SHIFT, VK_LCONTROL, VK_RCONTROL, VK_CONTROL };

    ZeroMemory(inputs, sizeof(inputs));
    for (int i = 0; i < 6; ++i) {
        if (GetAsyncKeyState(keys[i]) & 0x8000) {
            inputs[count].type = INPUT_KEYBOARD;
            inputs[count].ki.wVk = keys[i];
            inputs[count].ki.dwFlags = KEYEVENTF_KEYUP;
            count++;
        }
    }
    if (count > 0) {
        SendInput((UINT)count, inputs, sizeof(INPUT));
    }
}

static wchar_t *clipboard_get_text(HWND hwnd) {
    wchar_t *result = NULL;
    if (!OpenClipboard(hwnd)) {
        return NULL;
    }

    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
    if (hData != NULL) {
        const wchar_t *locked = (const wchar_t *)GlobalLock(hData);
        if (locked != NULL) {
            size_t len = wcslen(locked);
            result = (wchar_t *)malloc((len + 1) * sizeof(wchar_t));
            if (result != NULL) {
                memcpy(result, locked, (len + 1) * sizeof(wchar_t));
            }
            GlobalUnlock(hData);
        }
    }

    CloseClipboard();
    return result;
}

static bool clipboard_set_text(HWND hwnd, const wchar_t *text) {
    if (!OpenClipboard(hwnd)) {
        return false;
    }

    EmptyClipboard();
    size_t bytes = (wcslen(text) + 1) * sizeof(wchar_t);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!hMem) {
        CloseClipboard();
        return false;
    }

    void *dest = GlobalLock(hMem);
    if (!dest) {
        GlobalFree(hMem);
        CloseClipboard();
        return false;
    }

    memcpy(dest, text, bytes);
    GlobalUnlock(hMem);

    if (!SetClipboardData(CF_UNICODETEXT, hMem)) {
        GlobalFree(hMem);
        CloseClipboard();
        return false;
    }

    CloseClipboard();
    return true;
}

static bool clipboard_clear(HWND hwnd) {
    if (!OpenClipboard(hwnd)) {
        return false;
    }
    EmptyClipboard();
    CloseClipboard();
    return true;
}

/* Returns true if any character was changed. */
static bool convert_yeh_utf16(wchar_t *text) {
    bool has_persian = false;
    bool has_arabic = false;

    for (size_t i = 0; text[i] != L'\0'; ++i) {
        if (text[i] == PERSIAN_YEH) {
            has_persian = true;
            break;
        }
        if (text[i] == ARABIC_YEH) {
            has_arabic = true;
        }
    }

    if (!has_persian && !has_arabic) {
        return false;
    }

    wchar_t from = has_persian ? PERSIAN_YEH : ARABIC_YEH;
    wchar_t to   = has_persian ? ARABIC_YEH  : PERSIAN_YEH;

    for (size_t i = 0; text[i] != L'\0'; ++i) {
        if (text[i] == from) {
            text[i] = to;
        }
    }
    return true;
}

static void handle_convert_hotkey(HWND hwnd) {
    if (!g_enabled) {
        return;
    }

    /* Wait briefly for Shift / X to be physically released */
    for (int i = 0; i < 20; ++i) {
        if (!(GetAsyncKeyState(VK_SHIFT) & 0x8000) && !(GetAsyncKeyState('X') & 0x8000)) {
            break;
        }
        Sleep(15);
    }

    release_modifier_keys();

    wchar_t *backup = clipboard_get_text(hwnd);
    DWORD seq_before = GetClipboardSequenceNumber();

    clipboard_clear(hwnd);
    seq_before = GetClipboardSequenceNumber();

    Sleep(30);
    send_ctrl_key('C');

    /* Wait up to 500ms for target app to update clipboard */
    bool updated = false;
    for (int i = 0; i < 50; ++i) {
        Sleep(10);
        if (GetClipboardSequenceNumber() != seq_before) {
            updated = true;
            break;
        }
    }

    wchar_t *selected = updated ? clipboard_get_text(hwnd) : NULL;
    if (selected != NULL && selected[0] != L'\0' && convert_yeh_utf16(selected)) {
        if (clipboard_set_text(hwnd, selected)) {
            Sleep(50);
            send_ctrl_key('V');
            Sleep(220);
        }
    }

    free(selected);

    if (backup != NULL) {
        clipboard_set_text(hwnd, backup);
        free(backup);
    } else {
        clipboard_clear(hwnd);
    }
}

static void update_tray_tooltip(void) {
    if (g_enabled) {
        wcsncpy(g_nid.szTip, L"FAdobe (Active - Ctrl+Shift+X)", 127);
    } else {
        wcsncpy(g_nid.szTip, L"FAdobe (Paused)", 127);
    }
    g_nid.szTip[127] = L'\0';
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
}

static void show_tray_menu(HWND hwnd) {
    HMENU hMenu = CreatePopupMenu();
    if (!hMenu) {
        return;
    }

    AppendMenuW(hMenu, MF_STRING, ID_TRAY_TOGGLE,
                g_enabled ? L"Disable (Ctrl+Shift+X)" : L"Enable (Ctrl+Shift+X)");
    AppendMenuW(hMenu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(hMenu, MF_STRING | MF_GRAYED, 0, L"Developed with \uD83E\uDD0D by Alireza_apn");
    AppendMenuW(hMenu, MF_STRING, ID_TRAY_ABOUT, L"About FAdobe");
    AppendMenuW(hMenu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(hMenu, MF_STRING, ID_TRAY_EXIT, L"Exit FAdobe");

    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    TrackPopupMenu(hMenu, TPM_BOTTOMALIGN | TPM_LEFTALIGN, pt.x, pt.y, 0, hwnd, NULL);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(hMenu);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_HOTKEY:
            if (wParam == ID_HOTKEY_CONVERT) {
                handle_convert_hotkey(hwnd);
            }
            return 0;

        case WM_TRAYICON:
            if (lParam == WM_RBUTTONUP || lParam == WM_CONTEXTMENU) {
                show_tray_menu(hwnd);
            } else if (lParam == WM_LBUTTONDBLCLK) {
                g_enabled = !g_enabled;
                update_tray_tooltip();
            }
            return 0;

        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_TRAY_TOGGLE:
                    g_enabled = !g_enabled;
                    update_tray_tooltip();
                    break;
                case ID_TRAY_ABOUT:
                    MessageBoxW(
                        hwnd,
                        L"FAdobe v2.0.1\n"
                        L"Persian Yeh (\u06CC) <-> Arabic Yeh (\u064A) converter\n"
                        L"Shortcut: Ctrl + Shift + X\n\n"
                        L"Developed with \uD83E\uDD0D by Alireza_apn",
                        L"About FAdobe",
                        MB_OK | MB_ICONINFORMATION
                    );
                    break;
                case ID_TRAY_EXIT:
                    DestroyWindow(hwnd);
                    break;
            }
            return 0;

        case WM_DESTROY:
            UnregisterHotKey(hwnd, ID_HOTKEY_CONVERT);
            Shell_NotifyIconW(NIM_DELETE, &g_nid);
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)pCmdLine;
    (void)nCmdShow;

    HANDLE hMutex = CreateMutexW(NULL, TRUE, L"Local\\FAdobeSingleInstanceMutex");
    if (hMutex != NULL && GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(hMutex);
        return 0;
    }

    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_APPICON));
    wc.hIconSm = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_APPICON));
    wc.lpszClassName = CLASS_NAME;

    if (!RegisterClassExW(&wc)) {
        if (hMutex) CloseHandle(hMutex);
        return 1;
    }

    HWND hwnd = CreateWindowExW(
        0, CLASS_NAME, L"FAdobe",
        0, 0, 0, 0, 0,
        HWND_MESSAGE, NULL, hInstance, NULL
    );

    if (!hwnd) {
        if (hMutex) CloseHandle(hMutex);
        return 1;
    }

    if (!RegisterHotKey(hwnd, ID_HOTKEY_CONVERT, MOD_CONTROL | MOD_SHIFT | MOD_NOREPEAT, 'X')) {
        MessageBoxW(
            NULL,
            L"Could not register Ctrl+Shift+X. Another application may already be using this hotkey.",
            L"FAdobe",
            MB_OK | MB_ICONWARNING
        );
    }

    ZeroMemory(&g_nid, sizeof(g_nid));
    g_nid.cbSize = sizeof(g_nid);
    g_nid.hWnd = hwnd;
    g_nid.uID = 1;
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    g_nid.uCallbackMessage = WM_TRAYICON;
    g_nid.hIcon = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_APPICON));
    wcsncpy(g_nid.szTip, L"FAdobe (Active - Ctrl+Shift+X)", 127);
    Shell_NotifyIconW(NIM_ADD, &g_nid);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (hMutex) {
        ReleaseMutex(hMutex);
        CloseHandle(hMutex);
    }
    return 0;
}
