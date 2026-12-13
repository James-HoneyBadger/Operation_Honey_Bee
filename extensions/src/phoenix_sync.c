#define PHOENIX_BUILD
#include "phoenix_sync.h"
typedef struct waiter {
    struct waiter *next;
    volatile LONG *address;
    HANDLE event;
    BOOL signaled;
} WAITER;
static CRITICAL_SECTION lock;
static WAITER *head;
BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID reserved) {
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        if (!InitializeCriticalSectionAndSpinCount(&lock, 0)) return FALSE;
        DisableThreadLibraryCalls(h);
    } else if (reason == DLL_PROCESS_DETACH && !reserved) {
        DeleteCriticalSection(&lock);
    }
    return TRUE;
}
BOOL WINAPI PhoenixWaitAddress32(volatile LONG *address, LONG expected, DWORD ms) {
    WAITER w, **p;
    DWORD result, error;
    if (!address || ((ULONG_PTR)address & 3)) {
        SetLastError(ERROR_INVALID_PARAMETER); return FALSE;
    }
    EnterCriticalSection(&lock);
    if (InterlockedCompareExchange(address, 0, 0) != expected) {
        LeaveCriticalSection(&lock); return TRUE;
    }
    w.event = CreateEventA(NULL, FALSE, FALSE, NULL);
    if (!w.event) {
        error=GetLastError(); LeaveCriticalSection(&lock); SetLastError(error); return FALSE;
    }
    w.address=address; w.signaled=FALSE; w.next=head; head=&w;
    LeaveCriticalSection(&lock);
    result=WaitForSingleObject(w.event, ms);
    error=GetLastError();
    EnterCriticalSection(&lock);
    for (p=&head; *p && *p!=&w; p=&(*p)->next) {}
    if (*p) *p=w.next;
    LeaveCriticalSection(&lock);
    CloseHandle(w.event);
    if (result==WAIT_OBJECT_0) return TRUE;
    SetLastError(result==WAIT_TIMEOUT ? ERROR_TIMEOUT : error);
    return FALSE;
}
static void wake(volatile LONG *address, BOOL all) {
    WAITER *p;
    EnterCriticalSection(&lock);
    for (p=head; p; p=p->next) {
        if (p->address==address && !p->signaled && SetEvent(p->event)) {
            p->signaled=TRUE;
            if (!all) break;
        }
    }
    LeaveCriticalSection(&lock);
}
void WINAPI PhoenixWakeAddressOne(volatile LONG *address) { wake(address,FALSE); }
void WINAPI PhoenixWakeAddressAll(volatile LONG *address) { wake(address,TRUE); }

DWORD WINAPI PhoenixPendingAddress32(volatile LONG *address) {
    DWORD n=0; WAITER *p;
    EnterCriticalSection(&lock);
    for (p=head; p; p=p->next) if(p->address==address && !p->signaled) ++n;
    LeaveCriticalSection(&lock);
    return n;
}
