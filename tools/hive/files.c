#define UNICODE
#define _UNICODE
#define _WIN32_WINNT 0x0500
#include <shlobj.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>
#define N 260
#define DONE (WM_APP + 1)
typedef struct {
    WCHAR path[N];
    ULONGLONG size;
} Item;
static Item top[100];
static HWND mainw, dir, term, list, status;
static WCHAR root[N], src[N], dst[N], summary[512];
static char query[128];
static int mode, count, errors, hits, files, busy;
static volatile LONG stop;
static ULONGLONG total;
static HANDLE reader(const WCHAR *p) {
    return CreateFileW(p, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                       FILE_FLAG_SEQUENTIAL_SCAN, NULL);
}
static int compare(const WCHAR *a, const WCHAR *b) {
    HANDLE x = reader(a), y = reader(b);
    char u[32768], v[32768];
    DWORD n, m;
    int rc = -1;
    if (x != INVALID_HANDLE_VALUE && y != INVALID_HANDLE_VALUE)
        for (;;) {
            if (stop) {
                rc = -2;
                break;
            }
            if (!ReadFile(x, u, sizeof u, &n, NULL) || !ReadFile(y, v, sizeof v, &m, NULL))
                break;
            if (n != m || memcmp(u, v, n)) {
                rc = 0;
                break;
            }
            if (!n) {
                rc = 1;
                break;
            }
        }
    if (x != INVALID_HANDLE_VALUE)
        CloseHandle(x);
    if (y != INVALID_HANDLE_VALUE)
        CloseHandle(y);
    return rc;
}
static int copycheck(const WCHAR *a, const WCHAR *b) {
    HANDLE lock = reader(a);
    int r = -1;
    if (lock == INVALID_HANDLE_VALUE)
        return -1;
    if (CopyFileW(a, b, TRUE))
        r = compare(a, b);
    else
        r = -3;
    CloseHandle(lock);
    return r;
}
static int contains(const WCHAR *p) {
    HANDLE h = reader(p);
    char buf[32768 + 128];
    DWORD n;
    int k = 0, len = strlen(query), rc = 0, i;
    if (h == INVALID_HANDLE_VALUE)
        return -1;
    while (!stop) {
        if (!ReadFile(h, buf + k, 32768, &n, NULL)) {
            rc = -1;
            break;
        }
        if (!n)
            break;
        n += k;
        for (i = 0; i < (int)n; i++)
            if (buf[i] >= 'A' && buf[i] <= 'Z')
                buf[i] += 32;
        for (i = 0; i + len <= (int)n; i++)
            if (buf[i] == query[0] && !memcmp(buf + i, query, len)) {
                rc = 1;
                goto end;
            }
        k = (int)n < len ? (int)n : len - 1;
        memmove(buf, buf + n - k, k);
    }
end:
    CloseHandle(h);
    return rc;
}
static void walk(const WCHAR *base) {
    WIN32_FIND_DATAW d;
    HANDLE h;
    WCHAR p[N];
    int l = wcslen(base), i;
    if (l > N - 5) {
        errors++;
        return;
    }
    wcscpy(p, base);
    if (p[l - 1] != L'\\')
        p[l++] = L'\\';
    wcscpy(p + l, L"*");
    h = FindFirstFileW(p, &d);
    if (h == INVALID_HANDLE_VALUE) {
        if (GetLastError() != ERROR_FILE_NOT_FOUND)
            errors++;
        return;
    }
    do {
        ULONGLONG size;
        if (stop)
            break;
        if (!wcscmp(d.cFileName, L".") || !wcscmp(d.cFileName, L".."))
            continue;
        if (l + wcslen(d.cFileName) >= N ||
            (d.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
            errors++;
            continue;
        }
        wcscpy(p + l, d.cFileName);
        if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            walk(p);
            continue;
        }
        size = ((ULONGLONG)d.nFileSizeHigh << 32) | d.nFileSizeLow;
        total += size;
        files++;
        if (mode == 2) {
            int r = contains(p);
            if (r < 0)
                errors++;
            if (r != 1)
                continue;
        }
        hits++;
        for (i = count; i > 0 && top[i - 1].size < size; i--)
            if (i < 100)
                top[i] = top[i - 1];
        if (i < 100) {
            top[i].size = size;
            wcscpy(top[i].path, p);
            if (count < 100)
                count++;
        }
    } while (FindNextFileW(h, &d));
    if (!stop && GetLastError() != ERROR_NO_MORE_FILES)
        errors++;
    FindClose(h);
}
static DWORD WINAPI worker(void *unused) {
    if (mode <= 2) {
        count = errors = hits = files = 0;
        total = 0;
        walk(root);
        _snwprintf(summary, 510,
                   L"%ls%d files  |  %I64u bytes  |  %d matches  |  %d shown  |  %d skipped",
                   stop ? L"Stopped. " : L"", files, total, hits, count, errors);
    } else {
        int r = mode == 3 ? compare(src, dst) : copycheck(src, dst);
        wcscpy(summary,
               r == 1   ? (mode == 3 ? L"Identical contents." : L"Copy verified byte for byte.")
               : r == 0 ? L"Contents differ."
               : r == -3 ? L"Copy failed. Existing files are never overwritten."
               : r == -2 ? L"Verification stopped. Copy may be unverified."
                         : L"Read error. Verification failed.");
    }
    PostMessage(mainw, DONE, 0, 0);
    return 0;
}
static HWND ctl(WCHAR *cl, WCHAR *label, int id, DWORD style, int x, int y, int w, int h) {
    HWND a = CreateWindowExW(id == 6 || id == 7 || id == 8 ? WS_EX_CLIENTEDGE : 0, cl, label,
                             WS_CHILD | WS_VISIBLE | style, x, y, w, h, mainw,
                             (HMENU)(INT_PTR)id, NULL, NULL);
    SendMessage(a, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
    return a;
}
static int pick(WCHAR *p, int save, WCHAR *title) {
    OPENFILENAMEW o = {0};
    o.lStructSize = sizeof(o);
    o.hwndOwner = mainw;
    o.lpstrTitle = title;
    o.lpstrFile = p;
    o.nMaxFile = N;
    o.lpstrFilter = L"All files\0*.*\0";
    o.Flags =
        OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | (save ? 0 : OFN_FILEMUSTEXIST);
    p[0] = 0;
    return save ? GetSaveFileNameW(&o) : GetOpenFileNameW(&o);
}
static void enable(int active) {
    int i;
    busy = active;
    for (i = 1; i <= 8; i++)
        EnableWindow(GetDlgItem(mainw, i), !active);
    EnableWindow(GetDlgItem(mainw, 9), active && mode != 4);
}
static LRESULT CALLBACK proc(HWND w, UINT msg, WPARAM a, LPARAM b) {
    int i;
    WCHAR t[512];
    HANDLE th;
    switch (msg) {
    case WM_CREATE:
        mainw = w;
        ctl(L"STATIC", L"Folder", 0, 0, 12, 13, 54, 20);
        dir = ctl(L"EDIT", L"C:\\HBHive", 6, WS_TABSTOP | ES_AUTOHSCROLL, 69, 9, 421, 24);
        SendMessage(dir, EM_SETLIMITTEXT, N - 1, 0);
        ctl(L"BUTTON", L"&Browse...", 5, WS_TABSTOP, 496, 8, 93, 26);
        ctl(L"STATIC", L"Contains", 0, 0, 12, 46, 55, 20);
        term = ctl(L"EDIT", L"Honey Bee", 7, WS_TABSTOP | ES_AUTOHSCROLL, 69, 42, 250, 24);
        SendMessage(term, EM_SETLIMITTEXT, 127, 0);
        ctl(L"BUTTON", L"&Find text", 2, WS_TABSTOP, 325, 41, 90, 26);
        ctl(L"BUTTON", L"&Largest files", 1, WS_TABSTOP, 420, 41, 103, 26);
        ctl(L"BUTTON", L"&Stop", 9, WS_TABSTOP, 528, 41, 61, 26);
        ctl(L"STATIC",
            L"Bytes                   File path     (double-click to show in Explorer)", 0, 0,
            12, 78, 560, 18);
        list = ctl(L"LISTBOX", L"", 8,
                   WS_TABSTOP | LBS_NOTIFY | WS_HSCROLL | WS_VSCROLL | LBS_NOINTEGRALHEIGHT, 12,
                   98, 577, 187);
        SendMessage(list, LB_SETHORIZONTALEXTENT, 2100, 0);
        status = ctl(L"STATIC",
                     L"Text search ignores ASCII case. Results show the largest 100 files.", 0,
                     0, 12, 294, 577, 34);
        ctl(L"BUTTON", L"&Compare two files...", 3, WS_TABSTOP, 12, 331, 154, 28);
        ctl(L"BUTTON", L"&Verified copy...", 4, WS_TABSTOP, 173, 331, 141, 28);
        ctl(L"STATIC", L"Choose files independently of the scan.", 0, 0, 326, 337, 265, 20);
        enable(0);
        return 0;
    case WM_COMMAND:
        i = LOWORD(a);
        if (i == 9) {
            InterlockedExchange(&stop, 1);
            return 0;
        }
        if (busy)
            return 0;
        if (i == 8 && HIWORD(a) == LBN_DBLCLK) {
            int j = SendMessage(list, LB_GETCURSEL, 0, 0);
            if (j >= 0 && j < count) {
                wsprintfW(t, L"/select,\"%s\"", top[j].path);
                ShellExecuteW(w, L"open", L"explorer.exe", t, NULL, SW_SHOW);
            }
            return 0;
        }
        if (i == 5) {
            BROWSEINFOW bi = {0};
            LPITEMIDLIST p;
            bi.hwndOwner = w;
            bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
            bi.lpszTitle = L"Choose a folder to scan";
            p = SHBrowseForFolderW(&bi);
            if (p) {
                if (SHGetPathFromIDListW(p, t))
                    SetWindowTextW(dir, t);
                CoTaskMemFree(p);
            }
            return 0;
        }
        if (i < 1 || i > 4)
            return 0;
        mode = i;
        if (mode <= 2) {
            DWORD attr;
            GetWindowTextW(dir, root, N);
            attr = GetFileAttributesW(root);
            if (attr == INVALID_FILE_ATTRIBUTES || !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
                SetWindowTextW(status, L"Choose an existing folder.");
                return 0;
            }
            if (mode == 2) {
                int j;
                GetWindowTextW(term, t, 128);
                for (j = 0; t[j] && t[j] < 128; j++)
                    query[j] = (t[j] >= 65 && t[j] <= 90) ? t[j] + 32 : t[j];
                query[j] = 0;
                if (!j || t[j]) {
                    SetWindowTextW(status, L"Enter 1 to 127 ASCII characters.");
                    return 0;
                }
            }
            SendMessage(list, LB_RESETCONTENT, 0, 0);
        } else if (!pick(src, 0, L"Choose the first file") ||
                   !pick(dst, i == 4,
                         i == 4 ? L"Choose a NEW destination name" : L"Choose the second file"))
            return 0;
        stop = 0;
        enable(1);
        SetWindowTextW(status, L"Working...");
        th = CreateThread(NULL, 0, worker, NULL, 0, NULL);
        if (th)
            CloseHandle(th);
        else {
            enable(0);
            SetWindowTextW(status, L"Cannot start worker.");
        }
        return 0;
    case DONE:
        if (mode <= 2)
            for (i = 0; i < count; i++) {
                _snwprintf(t, 510, L"%12I64u    %ls", top[i].size, top[i].path);
                SendMessageW(list, LB_ADDSTRING, 0, (LPARAM)t);
            }
        enable(0);
        SetWindowTextW(status, summary);
        return 0;
    case WM_CLOSE:
        if (busy) {
            if (mode != 4)
                InterlockedExchange(&stop, 1);
            SetWindowTextW(status, L"Wait for the operation to finish before closing.");
            return 0;
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(w, msg, a, b);
}
static int selftest(void) {
    WCHAR temp[N], folder[N], a[N], b[N];
    char block[32775];
    DWORD n;
    HANDLE h;
    int ok = 0;
    if (!GetTempPathW(N, temp) || wcslen(temp) > 200)
        return 0;
    wsprintfW(folder, L"%sHB test %lu-%lu", temp, GetCurrentProcessId(), GetTickCount());
    if (!CreateDirectoryW(folder, NULL))
        return 0;
    wsprintfW(a, L"%s\\A one.txt", folder);
    wsprintfW(b, L"%s\\B two.txt", folder);
    memset(block, 'x', sizeof block);
    memcpy(block + 32765, "HoNeY Bee", 9);
    h = CreateFileW(a, GENERIC_WRITE, 0, NULL, CREATE_NEW, 0, NULL);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    WriteFile(h, block, sizeof block, &n, NULL);
    CloseHandle(h);
    if (n != sizeof block || copycheck(a, b) != 1)
        goto end;
    strcpy(query, "honey bee");
    mode = 2;
    walk(folder);
    if (count != 2 || errors || total != 2 * sizeof block)
        goto end;
    h = CreateFileW(b, GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
    if (h == INVALID_HANDLE_VALUE)
        goto end;
    WriteFile(h, "z", 1, &n, NULL);
    CloseHandle(h);
    if (compare(a, b) != 0 || copycheck(a, b) != -3 || compare(a, b) != 0)
        goto end;
    h = CreateFileW(b, GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
    if (h == INVALID_HANDLE_VALUE)
        goto end;
    SetEndOfFile(h);
    CloseHandle(h);
    mode = 1;
    count = hits = files = 0;
    total = 0;
    walk(folder);
    ok = count == 2 && top[0].size == sizeof block && !top[1].size && compare(a, b) == 0 &&
         contains(b) == 0;
end:
    DeleteFileW(a);
    DeleteFileW(b);
    RemoveDirectoryW(folder);
    return ok;
}
int WINAPI WinMain(HINSTANCE h, HINSTANCE prev, LPSTR line, int show) {
    WNDCLASSW c = {0};
    MSG m;
    HWND w;
    if (!strcmp(line, "/test"))
        return selftest() ? 0 : 1;
    OleInitialize(NULL);
    c.hInstance = h;
    c.lpfnWndProc = proc;
    c.hCursor = LoadCursor(NULL, IDC_ARROW);
    c.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    c.lpszClassName = L"HBFiles";
    RegisterClassW(&c);
    w = CreateWindowW(c.lpszClassName, L"Honey Bee Files   |   Windows 2000",
                      WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, 12, 12, 608, 395, NULL, NULL, h,
                      NULL);
    if (!w)
        return 1;
    ShowWindow(w, show);
    SetFocus(dir);
    while (GetMessageW(&m, NULL, 0, 0) > 0) {
        if (!IsDialogMessageW(w, &m)) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
    }
    OleUninitialize();
    return 0;
}
