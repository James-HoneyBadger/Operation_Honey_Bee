#define PHOENIX_CLOCK_BUILD
#include "phoenix_clock.h"
static CRITICAL_SECTION clock_lock;
static LARGE_INTEGER origin, rate;
static LONGLONG last;
static BOOL ready;
BOOL WINAPI DllMain(HINSTANCE h,DWORD reason,LPVOID reserved) {
    if(reason==DLL_PROCESS_ATTACH) {
        if(!InitializeCriticalSectionAndSpinCount(&clock_lock,0)) return FALSE;
        DisableThreadLibraryCalls(h);
    } else if(reason==DLL_PROCESS_DETACH && !reserved) DeleteCriticalSection(&clock_lock);
    return TRUE;
}
BOOL WINAPI PhoenixClockRead(LONGLONG *ticks,LONGLONG *frequency) {
    LARGE_INTEGER now;
    LONGLONG elapsed;
    if(!ticks || !frequency || ticks==frequency) {
        SetLastError(ERROR_INVALID_PARAMETER); return FALSE;
    }
    EnterCriticalSection(&clock_lock);
    if(!ready) {
        if(!QueryPerformanceFrequency(&rate) || rate.QuadPart<=0 ||
           !QueryPerformanceCounter(&origin) || origin.QuadPart<0) goto unavailable;
        ready=TRUE;
    }
    if(!QueryPerformanceCounter(&now)) goto unavailable;
    if(now.QuadPart>=origin.QuadPart) {
        elapsed=now.QuadPart-origin.QuadPart;
        if(elapsed>last) last=elapsed;
    }
    *ticks=last; *frequency=rate.QuadPart;
    LeaveCriticalSection(&clock_lock);
    return TRUE;
unavailable:
    LeaveCriticalSection(&clock_lock);
    SetLastError(ERROR_NOT_SUPPORTED);
    return FALSE;
}
