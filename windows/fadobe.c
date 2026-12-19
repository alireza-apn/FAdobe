/*
 * FAdobe v2.1.2 - Windows Native Utility (Win32 C)
 * Global Ctrl+Shift+X converter: Persian Yeh (U+06CC) <-> Arabic Yeh (U+064A)
 *
 * Architecture:
 *   - Main thread runs WH_KEYBOARD_LL + Tray UI with ZERO blocking calls so
 *     Windows never hits LowLevelHooksTimeout or drops the hook.
 *   - Actual copy / convert / paste runs on a short-lived worker thread with
 *     hardware scan codes, clipboard retry, and automatic Ctrl+C retry.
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

#define IDI_APPICON        101
#define WM_TRAYICON        (WM_APP + 1)
#define WM_APP_CONVERT     (WM_APP + 2)

#define ID_TRAY_CONVERT    1001
#define ID_TRAY_TOGGLE     1002
#define ID_TRAY_ABOUT      1003
#define ID_TRAY_EXIT       1004

#define PERSIAN_YEH        ((wchar_t)0x06CC)
#define ARABIC_YEH         ((wchar_t)0x064A)
#define SCANCODE_X         0x2D

static const wchar_t *CLASS_NAME = L"FAdobeHiddenWindowClass";
static HWND g_hwnd = NULL;
static HHOOK g_kbd_hook = NULL;
static NOTIFYICONDATAW g_nid;
static volatile LONG g_enabled = 1;
static volatile LONG g_busy = 0;

static void send_key_event(WORD vk, bool key_up) {
    INPUT input;
    ZeroMemory(&input, sizeof(input));
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vk;
    input.ki.wScan = (WORD)MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);
    input.ki.dwFlags = key_up ? KEYEVENTF_KEYUP : 0;
    SendInput(1, &input, sizeof(INPUT));
}

static void send_ctrl_key(WORD vk) {
    INPUT inputs[4];
    ZeroMemory(inputs, sizeof(inputs));

    WORD sc_ctrl = (WORD)MapVirtualKeyW(VK_CONTROL, MAPVK_VK_TO_VSC);
    WORD sc_key  = (WORD)MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);

    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_CONTROL;
    inputs[0].ki.wScan = sc_ctrl;

    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = vk;
    inputs[1].ki.wScan = sc_key;

    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = vk;
    inputs[2].ki.wScan = sc_key;
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;

    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_CONTROL;
    inputs[3].ki.wScan = sc_ctrl;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;

    SendInput(4, inputs, sizeof(INPUT));
}

static void release_modifier_keys(void) {
    WORD keys[] = {
        VK_LSHIFT, VK_RSHIFT, VK_SHIFT,
        VK_LCONTROL, VK_RCONTROL, VK_CONTROL,
        VK_LMENU, VK_RMENU, VK_MENU
    };
    for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); ++i) {
        if (GetAsyncKeyState(keys[i]) & 0x8000) {
            send_key_event(keys[i], true);
        }
    }
}

static bool open_clipboard_retry(HWND hwnd) {
    for (int i = 0; i < 20; ++i) {
        if (OpenClipboard(hwnd)) {
            return true;
        }
        Sleep(15);
    }
    return false;
}

static wchar_t *clipboard_get_text(HWND hwnd) {
    wchar_t *result = NULL;
    if (!open_clipboard_retry(hwnd)) {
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
    if (!open_clipboard_retry(hwnd)) {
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

static DWORD WINAPI convert_worker_thread(LPVOID lpParam) {
    HWND hwnd = (HWND)lpParam;

    /* Wait up to 750ms for user to physically release Ctrl / Shift / X */
    for (int i = 0; i < 50; ++i) {
        bool ctrl_down  = ((GetAsyncKeyState(VK_LCONTROL) | GetAsyncKeyState(VK_RCONTROL) | GetAsyncKeyState(VK_CONTROL)) & 0x8000) != 0;
        bool shift_down = ((GetAsyncKeyState(VK_LSHIFT)   | GetAsyncKeyState(VK_RSHIFT)   | GetAsyncKeyState(VK_SHIFT))   & 0x8000) != 0;
        bool x_down     = (GetAsyncKeyState('X') & 0x8000) != 0;
        if (!ctrl_down && !shift_down && !x_down) {
            break;
        }
        Sleep(15);
    }

    release_modifier_keys();
    Sleep(30);

    wchar_t *backup = clipboard_get_text(hwnd);

    /* Try Ctrl+C up to 2 times without clearing clipboard first; sequence number detects copy */
    bool updated = false;
    for (int attempt = 0; attempt < 2 && !updated; ++attempt) {
        if (attempt > 0) {
            release_modifier_keys();
            Sleep(30);
        }
        DWORD seq_before = GetClipboardSequenceNumber();
        send_ctrl_key('C');

        for (int i = 0; i < 30; ++i) {
            Sleep(10);
            if (GetClipboardSequenceNumber() != seq_before) {
                updated = true;
                break;
            }
        }
    }

    if (updated) {
        Sleep(20);
        wchar_t *selected = clipboard_get_text(hwnd);
        if (selected != NULL && selected[0] != L'\0' && convert_yeh_utf16(selected)) {
            if (clipboard_set_text(hwnd, selected)) {
                Sleep(50);
                release_modifier_keys();
                send_ctrl_key('V');
                Sleep(240);
            }
        }
        free(selected);

        if (backup != NULL) {
            clipboard_set_text(hwnd, backup);
        }
    }

    free(backup);
    InterlockedExchange(&g_busy, 0);
    return 0;
}

static void convert_clipboard_directly(HWND hwnd) {
    wchar_t *text = clipboard_get_text(hwnd);
    if (text != NULL && text[0] != L'\0' && convert_yeh_utf16(text)) {
        clipboard_set_text(hwnd, text);
    }
    free(text);
}

static LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const KBDLLHOOKSTRUCT *pkb = (const KBDLLHOOKSTRUCT *)lParam;
        if ((pkb->flags & LLKHF_INJECTED) == 0 && InterlockedCompareExchange(&g_enabled, 1, 1) == 1) {
            bool is_x = (pkb->vkCode == 'X') || (pkb->scanCode == SCANCODE_X);
            if (is_x) {
                bool ctrl_down  = ((GetAsyncKeyState(VK_LCONTROL) | GetAsyncKeyState(VK_RCONTROL)) & 0x8000) != 0;
                bool shift_down = ((GetAsyncKeyState(VK_LSHIFT)   | GetAsyncKeyState(VK_RSHIFT))   & 0x8000) != 0;
                bool alt_down   = ((GetAsyncKeyState(VK_LMENU)    | GetAsyncKeyState(VK_RMENU))    & 0x8000) != 0;
                if (ctrl_down && shift_down && !alt_down) {
                    if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                        if (InterlockedCompareExchange(&g_busy, 1, 0) == 0) {
                            PostMessageW(g_hwnd, WM_APP_CONVERT, 0, 0);
                        }
                    }
                    return 1; /* Swallow both X keydown and keyup while Ctrl+Shift is held */
                }
            }
        }
    }
    return CallNextHookEx(g_kbd_hook, nCode, wParam, lParam);
}

static void update_tray_tooltip(void) {
    g_nid.uFlags = NIF_TIP;
    if (InterlockedCompareExchange(&g_enabled, 1, 1) == 1) {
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

    bool enabled = InterlockedCompareExchange(&g_enabled, 1, 1) == 1;
    AppendMenuW(hMenu, MF_STRING, ID_TRAY_CONVERT, L"Convert Clipboard Now");
    AppendMenuW(hMenu, MF_STRING, ID_TRAY_TOGGLE,
                enabled ? L"Disable (Ctrl+Shift+X)" : L"Enable (Ctrl+Shift+X)");
    AppendMenuW(hMenu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(hMenu, MF_STRING | MF_GRAYED, 0, L"Developed with \U0001F90D by Alireza_apn");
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
        case WM_APP_CONVERT: {
            HANDLE hThread = CreateThread(NULL, 0, convert_worker_thread, hwnd, 0, NULL);
            if (hThread != NULL) {
                CloseHandle(hThread);
            } else {
                InterlockedExchange(&g_busy, 0);
            }
            return 0;
        }

        case WM_TRAYICON:
            if (lParam == WM_RBUTTONUP || lParam == WM_CONTEXTMENU) {
                show_tray_menu(hwnd);
            } else if (lParam == WM_LBUTTONDBLCLK) {
                LONG cur = InterlockedCompareExchange(&g_enabled, 1, 1);
                InterlockedExchange(&g_enabled, cur ? 0 : 1);
                update_tray_tooltip();
            }
            return 0;

        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_TRAY_CONVERT:
                    convert_clipboard_directly(hwnd);
                    break;
                case ID_TRAY_TOGGLE: {
                    LONG cur = InterlockedCompareExchange(&g_enabled, 1, 1);
                    InterlockedExchange(&g_enabled, cur ? 0 : 1);
                    update_tray_tooltip();
                    break;
                }
                case ID_TRAY_ABOUT:
                    MessageBoxW(
                        hwnd,
                        L"FAdobe v2.1.2\n"
                        L"Persian Yeh (\u06CC) <-> Arabic Yeh (\u064A) converter\n"
                        L"Shortcut: Ctrl + Shift + X\n\n"
                        L"Developed with \U0001F90D by Alireza_apn",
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
            if (g_kbd_hook) {
                UnhookWindowsHookEx(g_kbd_hook);
                g_kbd_hook = NULL;
            }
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

    g_hwnd = CreateWindowExW(
        0, CLASS_NAME, L"FAdobe",
        WS_OVERLAPPEDWINDOW, 0, 0, 0, 0,
        NULL, NULL, hInstance, NULL
    );

    if (!g_hwnd) {
        if (hMutex) CloseHandle(hMutex);
        return 1;
    }

    g_kbd_hook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, hInstance, 0);
    if (!g_kbd_hook) {
        MessageBoxW(
            NULL,
            L"Could not install keyboard listener for Ctrl+Shift+X.",
            L"FAdobe",
            MB_OK | MB_ICONERROR
        );
        DestroyWindow(g_hwnd);
        if (hMutex) CloseHandle(hMutex);
        return 1;
    }

    ZeroMemory(&g_nid, sizeof(g_nid));
    g_nid.cbSize = sizeof(g_nid);
    g_nid.hWnd = g_hwnd;
    g_nid.uID = 1;
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_INFO;
    g_nid.uCallbackMessage = WM_TRAYICON;
    g_nid.hIcon = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_APPICON));
    wcsncpy(g_nid.szTip, L"FAdobe (Active - Ctrl+Shift+X)", 127);
    wcsncpy(g_nid.szInfoTitle, L"FAdobe", 63);
    wcsncpy(g_nid.szInfo, L"Running in tray. Select text and press Ctrl+Shift+X.", 255);
    g_nid.dwInfoFlags = NIIF_INFO;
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
