#define _WIN32_WINNT 0x0500
#include <stdio.h>
#include <string.h>
#include <windows.h>
static int job = 3090, age = 99, theme, discard, quote;
static HWND edit;
static HFONT mono;
static HBRUSH bg;
static const char *quotes[] = {
    "OBSOLESCENCE IS AN OPINION.", "THE MAINFRAME IS UNDER THE DESK.",
    "PLEASE INSERT REEL 2 OF 32768.", "COBOL CALLED. IT WANTS ITS DECIMAL POINT BACK.",
    "HAVE YOU TRIED RE-IPL'ING THE HONEY BADGER?"};
static void line(HDC d, int y, const char *s) { TextOutA(d, 14, y, s, strlen(s)); }
static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM a, LPARAM b) {
    PAINTSTRUCT ps;
    HDC d;
    char s[256];
    MEMORYSTATUS mem;
    SYSTEMTIME t;
    int i;
    COLORREF ink[] = {RGB(102, 255, 156), RGB(255, 195, 60), RGB(119, 219, 255)};
    const char *keys[] = {"F1  Submit", "F2  Phosphor", "F3  Fortune", "F4  /dev/null",
                          "F5  Hive"};
    switch (m) {
    case WM_CREATE:
        mono =
            CreateFontA(-17, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, FIXED_PITCH, "Courier New");
        for (i = 0; i < 5; i++)
            CreateWindowA("BUTTON", keys[i], WS_VISIBLE | WS_CHILD, 13 + i * 111, 312, 105, 29,
                          w, (HMENU)(INT_PTR)(101 + i), NULL, NULL);
        edit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                               WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL, 14, 271, 546, 26, w,
                               NULL, NULL, NULL);
        SendMessage(edit, EM_SETLIMITTEXT, 120, 0);
        SetTimer(w, 1, 1000, NULL);
        return 0;
    case WM_TIMER:
        if (age < 99)
            age++;
        InvalidateRect(w, NULL, FALSE);
        return 0;
    case WM_COMMAND:
        switch (LOWORD(a)) {
        case 101:
            if (age >= 6) {
                job++;
                age = 0;
            }
            break;
        case 102:
            theme = (theme + 1) % 3;
            break;
        case 103:
            quote = (quote + 1) % 5;
            break;
        case 104:
            SetWindowTextA(edit, "");
            SendMessage(edit, EM_EMPTYUNDOBUFFER, 0, 0);
            discard++;
            break;
        case 105:
            ShellExecuteA(w, "open", "C:\\HBHive\\HIVE.EXE", NULL, "C:\\HBHive", SW_SHOW);
            break;
        default:
            return 0;
        }
        InvalidateRect(w, NULL, FALSE);
        return 0;
    case WM_PAINT:
        d = BeginPaint(w, &ps);
        SelectObject(d, mono);
        SetBkMode(d, TRANSPARENT);
        {
            RECT r = {0, 0, 578, 270};
            FillRect(d, &r, bg);
        }
        SetTextColor(d, ink[theme]);
        GetLocalTime(&t);
        GlobalMemoryStatus(&mem);
        sprintf(s, "HB/3090   OPERATIONS     NODE NT5     %02d:%02d:%02d", t.wHour, t.wMinute,
                t.wSecond);
        line(d, 12, s);
        line(d, 38, "--- LIVE SYSTEM STATUS -----------------------------");
        sprintf(s, "REAL STORAGE %4lu MB    AVAILABLE %4lu MB", mem.dwTotalPhys >> 20,
                mem.dwAvailPhys >> 20);
        line(d, 60, s);
        sprintf(s, "LOAD %3lu%%  [", mem.dwMemoryLoad);
        for (i = 0; i < 32; i++)
            strcat(s, i * 100 < mem.dwMemoryLoad * 32 ? "#" : ".");
        strcat(s, "] RAM");
        line(d, 82, s);
        line(d, 112, "--- JES SIMULATOR ----------------------------------");
        sprintf(s, "JOB%05d  HONEYBEE    %s", job,
                age == 99 ? "READY"
                : age < 2 ? "INPUT"
                : age < 4 ? "EXEC  STEP01"
                : age < 6 ? "OUTPUT"
                          : "ENDED  CC 0000");
        line(d, 135, s);
        line(d, 160, age < 6 ? "//STEP01   EXEC PGM=IEFBR14" : quotes[quote]);
        SetTextColor(d, RGB(255, 212, 116));
        line(d, 194, "COMPLAINT DEPARTMENT   /dev/null");
        sprintf(s, "F4 discards text locally.    Discard count %04d", discard);
        line(d, 219, s);
        line(d, 242, "No files. No network. No appeal.");
        EndPaint(w, &ps);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(w, m, a, b);
}
int WINAPI WinMain(HINSTANCE h, HINSTANCE prev, LPSTR args, int show) {
    WNDCLASSA c = {0};
    MSG msg;
    HWND w;
    bg = CreateSolidBrush(RGB(5, 19, 22));
    c.hInstance = h;
    c.lpfnWndProc = proc;
    c.hCursor = LoadCursor(NULL, IDC_ARROW);
    c.hbrBackground = bg;
    c.lpszClassName = "HB3090";
    RegisterClassA(&c);
    w = CreateWindowA("HB3090", "Operation Honey Bee   /   Operator station 01",
                      WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN, 26, 24, 582,
                      383, NULL, NULL, h, NULL);
    if (!w)
        return 1;
    ShowWindow(w, show);
    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        if (msg.message == WM_KEYDOWN && msg.wParam >= VK_F1 && msg.wParam <= VK_F5) {
            if (!(msg.lParam & (1L << 30)))
                SendMessage(w, WM_COMMAND, 101 + msg.wParam - VK_F1, 0);
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
