/* Offline NT 5.0 baseline smoke test; no patch installation or network use. */
#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
#include <winsvc.h>
#include <stdio.h>
#include <string.h>
static unsigned passed, total;
static void result(const char *name, BOOL ok) {
    ++total; if (ok) ++passed;
    printf("%s %s\n", ok ? "PASS" : "FAIL", name);
}
static BOOL version(const char *name, WORD major, WORD minor) {
    char path[MAX_PATH];
    DWORD n, unused = 0;
    void *data;
    VS_FIXEDFILEINFO *info = NULL;
    UINT size = 0;
    BOOL ok = FALSE;
    n = GetSystemDirectoryA(path, MAX_PATH);
    if (!n || n >= MAX_PATH || n + strlen(name) + 2 > MAX_PATH) return FALSE;
    strcat(path, "\\"); strcat(path, name);
    n = GetFileVersionInfoSizeA(path, &unused);
    if (!n) return FALSE;
    data = HeapAlloc(GetProcessHeap(), 0, n);
    if (!data) return FALSE;
    if (GetFileVersionInfoA(path, 0, n, data) &&
        VerQueryValueA(data, "\\", (void **)&info, &size) &&
        size >= sizeof(*info) && info->dwSignature == 0xfeef04bd) {
        printf("  %s %u.%u.%u.%u\n", name,
            HIWORD(info->dwFileVersionMS), LOWORD(info->dwFileVersionMS),
            HIWORD(info->dwFileVersionLS), LOWORD(info->dwFileVersionLS));
        ok = major == 0 || (HIWORD(info->dwFileVersionMS) == major &&
                            LOWORD(info->dwFileVersionMS) >= minor);
    }
    HeapFree(GetProcessHeap(), 0, data);
    return ok;
}
static BOOL service(const char *name) {
    SC_HANDLE mgr = OpenSCManagerA(NULL, NULL, SC_MANAGER_CONNECT), svc;
    SERVICE_STATUS status;
    BOOL ok = FALSE;
    if (!mgr) return FALSE;
    svc = OpenServiceA(mgr, name, SERVICE_QUERY_STATUS);
    if (svc) {
        ok = QueryServiceStatus(svc, &status);
        if (ok) printf("  %s state %lu\n", name, (unsigned long)status.dwCurrentState);
        CloseServiceHandle(svc);
    }
    CloseServiceHandle(mgr);
    return ok;
}
static BOOL file_roundtrip(void) {
    char dir[MAX_PATH], name[MAX_PATH], actual[16];
    const char payload[] = "Honey Bee SP5";
    DWORD n = GetTempPathA(MAX_PATH, dir), written = 0, read = 0;
    HANDLE h;
    BOOL ok = FALSE;
    if (!n || n >= MAX_PATH || !GetTempFileNameA(dir, "HB5", 0, name)) return FALSE;
    h = CreateFileA(name, GENERIC_READ | GENERIC_WRITE, 0, NULL,
                    OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h != INVALID_HANDLE_VALUE) {
        ok = WriteFile(h, payload, sizeof(payload), &written, NULL) &&
             written == sizeof(payload) && FlushFileBuffers(h) &&
             SetFilePointer(h, 0, NULL, FILE_BEGIN) == 0 &&
             ReadFile(h, actual, sizeof(payload), &read, NULL) &&
             read == sizeof(payload) && !memcmp(actual, payload, sizeof(payload));
        CloseHandle(h);
    }
    return DeleteFileA(name) && ok;
}
static DWORD WINAPI worker(void *arg) { (void)arg; return 42; }
static BOOL thread_roundtrip(void) {
    HANDLE h = CreateThread(NULL, 0, worker, NULL, 0, NULL);
    DWORD rc = 0;
    BOOL ok;
    if (!h) return FALSE;
    ok = WaitForSingleObject(h, 5000) == WAIT_OBJECT_0 &&
         GetExitCodeThread(h, &rc) && rc == 42;
    CloseHandle(h); return ok;
}
static BOOL child_roundtrip(void) {
    char path[MAX_PATH], command[MAX_PATH + 20];
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    DWORD n = GetModuleFileNameA(NULL, path, MAX_PATH), rc = 0;
    BOOL ok;
    if (!n || n >= MAX_PATH) return FALSE;
    sprintf(command, "\"%s\" child", path);
    ZeroMemory(&si, sizeof(si)); si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    if (!CreateProcessA(path, command, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) return FALSE;
    ok = WaitForSingleObject(pi.hProcess, 5000) == WAIT_OBJECT_0 &&
         GetExitCodeProcess(pi.hProcess, &rc) && rc == 42;
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess); return ok;
}
int main(int argc, char **argv) {
    OSVERSIONINFOEXA os;
    if (argc == 2 && !strcmp(argv[1], "child")) return 42;
    ZeroMemory(&os, sizeof(os)); os.dwOSVersionInfoSize = sizeof(os);
    result("NT 5.0 build 2195 SP4", GetVersionExA((OSVERSIONINFOA *)&os) &&
           os.dwMajorVersion == 5 && os.dwMinorVersion == 0 &&
           os.dwBuildNumber == 2195 && os.wServicePackMajor == 4);
    result("MSI 3.1 file", version("msi.dll", 3, 1));
    result("BITS qmgr version readable", version("qmgr.dll", 0, 0));
    result("BITS service query", service("BITS"));
    result("DNS client version readable", version("dnsapi.dll", 0, 0));
    result("IE6 browser library", version("browseui.dll", 6, 0));
    result("Temporary file write/flush/read/delete", file_roundtrip());
    result("Native thread lifecycle", thread_roundtrip());
    result("Native child process and exit code", child_roundtrip());
    printf("SP5 smoke RESULT %u/%u\n", passed, total);
    return passed == total ? 0 : 1;
}
