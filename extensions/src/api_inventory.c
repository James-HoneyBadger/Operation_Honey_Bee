#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
static HANDLE out;
static void say(const char *s) { DWORD n; WriteFile(out,s,lstrlenA(s),&n,NULL); }
struct probe { const char *dll,*symbol; };
static const struct probe entries[] = {
    {"kernel32.dll","GetTickCount64"},
    {"kernel32.dll","QueryPerformanceCounter"},
    {"kernel32.dll","InitializeCriticalSectionEx"},
    {"kernel32.dll","InitializeConditionVariable"},
    {"kernel32.dll","SleepConditionVariableCS"},
    {"kernel32.dll","WakeAllConditionVariable"},
    {"kernel32.dll","WaitOnAddress"},
    {"kernel32.dll","WakeByAddressSingle"},
    {"kernel32.dll","GetFinalPathNameByHandleW"},
    {"kernel32.dll","GetFileInformationByHandleEx"},
    {"kernel32.dll","GetSystemTimePreciseAsFileTime"},
    {"kernel32.dll","GetNativeSystemInfo"},
    {"kernel32.dll","GetLogicalProcessorInformation"},
    {"kernel32.dll","CancelIoEx"},
    {"kernel32.dll","GetThreadId"},
    {"kernel32.dll","SetDllDirectoryW"},
    {"advapi32.dll","RegGetValueW"},
    {"bcrypt.dll","BCryptGenRandom"},
    {"ws2_32.dll","getaddrinfo"},
    {"user32.dll","SetProcessDPIAware"}
};
static void num(unsigned n) { char s[4]; s[0]=(char)('0'+n/10); s[1]=(char)('0'+n%10); s[2]=0; say(s); }
void WINAPI entry(void) {
    unsigned i,found=0;
    HMODULE m;
    char path[MAX_PATH];
    UINT n;
    out=GetStdHandle(STD_OUTPUT_HANDLE);
    say("PHOENIX API INVENTORY (presence only)\r\n");
    for(i=0;i<sizeof(entries)/sizeof(entries[0]);i++) {
        n=GetSystemDirectoryA(path,MAX_PATH);
        m=NULL;
        if(n && n<MAX_PATH && n+1+lstrlenA(entries[i].dll)<MAX_PATH) {
            lstrcatA(path,"\\"); lstrcatA(path,entries[i].dll);
            m=LoadLibraryA(path);
        }
        if(m && GetProcAddress(m,entries[i].symbol)) { say("+ "); ++found; }
        else say("- ");
        say(entries[i].symbol); say("\r\n");
        if(m) FreeLibrary(m);
    }
    say("PRESENT "); num(found); say("/"); num(sizeof(entries)/sizeof(entries[0])); say("\r\n");
    ExitProcess(0);
}
