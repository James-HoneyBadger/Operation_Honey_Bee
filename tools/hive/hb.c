#define _WIN32_WINNT 0x0500
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#define ROOT "C:\\HBHive"
#define CYG "C:\\HBCyg"
#define DEV "C:\\HBDev"
static char sys[MAX_PATH], win[MAX_PATH], cmd[512], base[1024];
static void init(void) {
    GetSystemDirectoryA(sys, MAX_PATH);
    GetWindowsDirectoryA(win, MAX_PATH);
    sprintf(cmd, "%s\\cmd.exe", sys);
    sprintf(base, "%s;%s;" ROOT, sys, win);
}
static void version(char *out, const char *file) {
    DWORD dummy, n = GetFileVersionInfoSizeA(file, &dummy);
    void *p = malloc(n);
    VS_FIXEDFILEINFO *v;
    UINT len;
    strcpy(out, "unavailable");
    if (n && p && GetFileVersionInfoA(file, 0, n, p) &&
        VerQueryValueA(p, "\\", (void **)&v, &len) && len >= sizeof(*v))
        sprintf(out, "%u.%u.%u.%u", HIWORD(v->dwFileVersionMS), LOWORD(v->dwFileVersionMS),
                HIWORD(v->dwFileVersionLS), LOWORD(v->dwFileVersionLS));
    free(p);
}
static void report(char *s) {
    OSVERSIONINFOA o = {0};
    MEMORYSTATUS m;
    SYSTEM_INFO i;
    char f[512], k[80], c[80], r[80] = "inherited", host[64] = "?";
    DWORD n = sizeof(host);
    o.dwOSVersionInfoSize = sizeof(o);
    GetVersionExA(&o);
    GetSystemInfo(&i);
    GlobalMemoryStatus(&m);
    GetComputerNameA(host, &n);
    sprintf(f, "%s\\kernel32.dll", sys);
    version(k, f);
    version(c, CYG "\\bin\\cygwin1.dll");
    if (GetEnvironmentVariableA("HB_ENV", r, sizeof(r)) >= sizeof(r))
        strcpy(r, "unknown");
    sprintf(s,
            "%s    |    Windows %lu.%lu.%lu   %s\r\nKernel32   %s     |     Cygwin   %s\r\n%lu "
            "CPU    |    %lu MB RAM    |    %lu MB free    |    %lu min up\r\nEnvironment   %s "
            "   |    Extended API GetTickCount64   %s",
            host, o.dwMajorVersion, o.dwMinorVersion, o.dwBuildNumber, o.szCSDVersion, k, c,
            i.dwNumberOfProcessors, m.dwTotalPhys >> 20, m.dwAvailPhys >> 20,
            GetTickCount() / 60000, r,
            GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetTickCount64") ? "yes" : "no");
}
#ifndef PANEL
static int run(int id, int test) {
    char line[1024], path[1200];
    DWORD rc = 1;
    STARTUPINFOA si = {0};
    PROCESS_INFORMATION pi = {0};
    const char *names[] = {"CMD", "MSYS", "CYGWIN"};
    const char *dirs[] = {ROOT, DEV "\\demo", CYG};
    const char *bins[] = {"", DEV "\\msys\\bin;" DEV "\\gcc\\bin;", CYG "\\bin;"};
    sprintf(path, "%s%s", bins[id], base);
    SetEnvironmentVariableA("PATH", path);
    SetEnvironmentVariableA("HB_ENV", names[id]);
    SetEnvironmentVariableA("HOME", id == 2 ? "/home" : DEV "\\home");
    SetEnvironmentVariableA("TERM", id ? "cygwin" : NULL);
    SetEnvironmentVariableA("BASH_ENV", NULL);
    SetEnvironmentVariableA("ENV", NULL);
    if (!id)
        sprintf(line, "%s /d %s", cmd,
                test ? "/c " DEV "\\demo\\honey.exe" : "/k title Honey Bee - CMD");
    else
        sprintf(line, "%s\\bin\\bash.exe --noprofile --norc %s", id == 1 ? DEV "\\msys" : CYG,
                test
                    ? (id == 1
                           ? "-c \"echo MSYS $BASH_VERSION && gcc -dumpmachine && ./honey.exe\""
                           : "test.sh")
                    : "-i");
    si.cb = sizeof(si);
    if (!CreateProcessA(NULL, line, NULL, NULL, FALSE, 0, NULL, dirs[id], &si, &pi)) {
        printf("Launch error %lu\n", GetLastError());
        return 1;
    }
    CloseHandle(pi.hThread);
    WaitForSingleObject(pi.hProcess, INFINITE);
    GetExitCodeProcess(pi.hProcess, &rc);
    CloseHandle(pi.hProcess);
    if (test)
        printf("%s   %s   exit %lu\n", names[id], rc ? "FAIL" : "PASS", rc);
    return rc != 0;
}
int main(int argc, char **argv) {
    int i, bad = 0;
    char s[1024];
    init();
    setbuf(stdout, NULL);
    if (!strnicmp(strrchr(argv[0], 92) ? strrchr(argv[0], 92) + 1 : argv[0], "hbver", 5) ||
        (argc > 1 && !stricmp(argv[1], "ver"))) {
        report(s);
        puts(s);
        return 0;
    }
    if (argc == 2) {
        const char *a = argv[1];
        if (!stricmp(a, "test")) {
            for (i = 0; i < 3; i++)
                bad += run(i, 1);
            printf("Operation Honey Bee   %d/3 passed\n", 3 - bad);
            return bad;
        }
        if (!stricmp(a, "cmd"))
            return run(0, 0);
        if (!stricmp(a, "msys"))
            return run(1, 0);
        if (!stricmp(a, "cygwin"))
            return run(2, 0);
    }
    puts("HBENV cmd | msys | cygwin | ver | test");
    return 2;
}
#else
static HWND info;
static HFONT normal, bold;
static HBRUSH navy;
static LRESULT CALLBACK proc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    char s[1024];
    int i;
    HWND b;
    PAINTSTRUCT ps;
    HDC dc;
    const char *labels[] = {"&CMD", "&MSYS + GCC", "C&ygwin", "&Test all", "&Files"};
    const char *args[] = {"cmd", "msys", "cygwin", "test"};
    switch (msg) {
    case WM_CREATE:
        normal = CreateFontA(-16, 0, 0, 0, 400, 0, 0, 0, 0, 0, 0, 0, 0, "Tahoma");
        bold = CreateFontA(-23, 0, 0, 0, 700, 0, 0, 0, 0, 0, 0, 0, 0, "Tahoma");
        navy = CreateSolidBrush(RGB(25, 48, 66));
        info = CreateWindowA("STATIC", "", WS_CHILD | WS_VISIBLE, 19, 75, 526, 88, w, NULL,
                             NULL, NULL);
        SendMessage(info, WM_SETFONT, (WPARAM)normal, 1);
        for (i = 0; i < 5; i++) {
            b = CreateWindowA("BUTTON", labels[i], WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                              17 + i * 107, 175, 101, 36, w, (HMENU)(INT_PTR)(100 + i), NULL,
                              NULL);
            SendMessage(b, WM_SETFONT, (WPARAM)normal, 1);
        }
        SetTimer(w, 1, 3000, NULL);
        report(s);
        SetWindowTextA(info, s);
        return 0;
    case WM_TIMER:
        report(s);
        SetWindowTextA(info, s);
        return 0;
    case WM_PAINT: {
        RECT r = {0, 0, 564, 58};
        dc = BeginPaint(w, &ps);
        FillRect(dc, &r, navy);
        SetBkMode(dc, TRANSPARENT);
        SelectObject(dc, bold);
        SetTextColor(dc, RGB(255, 204, 86));
        TextOutA(dc, 17, 14, "Operation Honey Bee", 19);
        SelectObject(dc, normal);
        SetTextColor(dc, RGB(255, 255, 255));
        TextOutA(dc, 345, 20, "PHOENIX   /   SYSOP   01", 24);
        EndPaint(w, &ps);
        return 0;
    }
    case WM_COMMAND:
        i = LOWORD(wp) - 100;
        if (i == 4) {
            ShellExecuteA(w, "open", ROOT, NULL, NULL, SW_SHOW);
            return 0;
        }
        if (i >= 0 && i < 4) {
            sprintf(s, "/d /%c " ROOT "\\HBENV.EXE %s", i == 3 ? 'k' : 'c', args[i]);
            if ((INT_PTR)ShellExecuteA(w, "open", cmd, s, ROOT, SW_SHOW) <= 32)
                MessageBoxA(w, "Cannot start CMD", "Honey Bee", MB_OK);
            return 0;
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(w, msg, wp, lp);
}
int WINAPI WinMain(HINSTANCE h, HINSTANCE prev, LPSTR line, int show) {
    WNDCLASSA c = {0};
    MSG m;
    HWND w;
    init();
    c.lpfnWndProc = proc;
    c.hInstance = h;
    c.lpszClassName = "HBHive";
    c.hCursor = LoadCursor(NULL, IDC_ARROW);
    c.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    RegisterClassA(&c);
    w = CreateWindowA("HBHive", "Honey Bee  |  System console",
                      WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, 32, 65, 570, 258, NULL, NULL, h,
                      NULL);
    if (!w)
        return 1;
    ShowWindow(w, show);
    while (GetMessageA(&m, NULL, 0, 0) > 0) {
        if (!IsDialogMessageA(w, &m)) {
            TranslateMessage(&m);
            DispatchMessageA(&m);
        }
    }
    return 0;
}
#endif
