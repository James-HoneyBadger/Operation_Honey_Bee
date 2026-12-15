#include "../src/phoenix_sync.h"
static HANDLE output;
static DWORD passes, failures;
static volatile LONG value, completed, other;
static void say(const char *s) {
    DWORD n;
    WriteFile(output,s,lstrlenA(s),&n,NULL);
}
static void hex(DWORD v) {
    char s[9]; int i;
    for (i=7;i>=0;--i) { s[i]="0123456789ABCDEF"[v&15]; v>>=4; }
    s[8]=0; say(s); say("\r\n");
}
static void check(BOOL ok,const char *name) {
    if(ok) { ++passes; say("PASS "); } else { ++failures; say("FAIL "); }
    say(name); say("\r\n");
}
static DWORD WINAPI worker(LPVOID ignored) {
    (void)ignored;
    while (InterlockedCompareExchange(&value,0,0)==0) {
        if (!PhoenixWaitAddress32(&value,0,3000) &&
            InterlockedCompareExchange(&value,0,0)==0) return 1;
    }
    InterlockedIncrement(&completed);
    return 0;
}
static DWORD WINAPI once(LPVOID address) {
    return PhoenixWaitAddress32((volatile LONG *)address,0,10000)?0:1;
}
static BOOL pending(volatile LONG *address,DWORD expected) {
    DWORD i;
    for(i=0;i<500;i++) {
        if(PhoenixPendingAddress32(address)==expected) return TRUE;
        Sleep(10);
    }
    return FALSE;
}
static BOOL join(HANDLE thread) {
    DWORD rc=1;
    return thread && WaitForSingleObject(thread,15000)==WAIT_OBJECT_0 &&
           GetExitCodeThread(thread,&rc) && rc==0;
}
void WINAPI entry(void) {
    HANDLE threads[4];
    unsigned i, round;
    BOOL ok=TRUE;
    DWORD rc, wait_rc;
    HANDLE a,b,c;
    BOOL registered, one, all;
    output=GetStdHandle(STD_OUTPUT_HANDLE);
    say("Operation Honey Bee native synchronization 0.1\r\n");
    value=1;
    check(PhoenixWaitAddress32(&value,0,0),"changed predicate");
    value=0;
    check(!PhoenixWaitAddress32(&value,0,10) && GetLastError()==ERROR_TIMEOUT,"timeout");
    check(!PhoenixWaitAddress32(NULL,0,0) && GetLastError()==ERROR_INVALID_PARAMETER,"invalid address");
    value=other=0;
    a=CreateThread(NULL,0,once,(LPVOID)&value,0,NULL);
    b=CreateThread(NULL,0,once,(LPVOID)&value,0,NULL);
    c=CreateThread(NULL,0,once,(LPVOID)&other,0,NULL);
    registered=a && b && c && pending(&value,2) && pending(&other,1);
    check(registered,"registered waiters");
    PhoenixWakeAddressOne(&value);
    one=registered && pending(&value,1) && PhoenixPendingAddress32(&other)==1;
    check(one,"wake one / address isolation");
    PhoenixWakeAddressAll(&value); PhoenixWakeAddressAll(&other);
    all=join(a); if(!join(b)) all=FALSE; if(!join(c)) all=FALSE;
    check(all && !PhoenixPendingAddress32(&value) && !PhoenixPendingAddress32(&other),"broadcast / cleanup");
    if(a) CloseHandle(a);
    if(b) CloseHandle(b);
    if(c) CloseHandle(c);
    for (round=0; round<100 && ok; ++round) {
        InterlockedExchange(&value,0); InterlockedExchange(&completed,0);
        for(i=0;i<4;i++) {
            threads[i]=CreateThread(NULL,0,worker,NULL,0,NULL);
            if(!threads[i]) { say("CreateThread error "); hex(GetLastError()); break; }
        }
        InterlockedExchange(&value,1);
        PhoenixWakeAddressAll(&value);
        if(i!=4) ok=FALSE;
        for (unsigned j=0;j<i;j++) {
            wait_rc=WaitForSingleObject(threads[j],15000);
            if(wait_rc!=WAIT_OBJECT_0) {
                say("single wait result "); hex(wait_rc); ok=FALSE;
            }
        }
        while(i) {
            --i;
            if(!GetExitCodeThread(threads[i],&rc) || rc!=0) { say("thread exit "); hex(rc); ok=FALSE; }
            CloseHandle(threads[i]);
        }
        if(completed!=4) { say("completed "); hex(completed); ok=FALSE; }
        if(!ok) { say("round "); hex(round); }
    }
    check(ok,"100 rounds / four threads / broadcast race");
    say(failures?"RESULT FAIL\r\n":"RESULT PASS\r\n");
    ExitProcess(failures?1:0);
}
