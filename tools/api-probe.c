/* Lazarus API inventory. VC6-compatible. Presence is not behavior. */
#include <windows.h>
#include <stdio.h>
struct probe { const char *dll; const char *name; };
int main(void) {
    unsigned i;
    static const struct probe tests[] = {
        {"kernel32.dll","GetModuleHandleExW"},
        {"kernel32.dll","GetNativeSystemInfo"},
        {"kernel32.dll","InitializeCriticalSectionAndSpinCount"},
        {"kernel32.dll","InitializeCriticalSectionEx"},
        {"kernel32.dll","GetTickCount64"},
        {"kernel32.dll","GetThreadId"},
        {"kernel32.dll","GetLogicalProcessorInformation"},
        {"kernel32.dll","SetDllDirectoryW"},
        {"kernel32.dll","GetFinalPathNameByHandleW"},
        {"kernel32.dll","GetFileInformationByHandleEx"},
        {"kernel32.dll","CancelIoEx"},
        {"kernel32.dll","GetSystemTimePreciseAsFileTime"},
        {"kernel32.dll","GetSystemWow64DirectoryW"},
        {"advapi32.dll","RegGetValueW"},
        {"ws2_32.dll","getaddrinfo"},
        {"ntdll.dll","RtlGetVersion"},
        {"user32.dll","SetProcessDPIAware"}
    };
    puts("dll,export,present");
    for(i=0;i<sizeof(tests)/sizeof(tests[0]);i++) {
        HMODULE m=LoadLibraryA(tests[i].dll);
        FARPROC f=m?GetProcAddress(m,tests[i].name):NULL;
        printf("%s,%s,%s\n",tests[i].dll,tests[i].name,f?"yes":"no");
        if(m) FreeLibrary(m);
    }
    return 0;
}
