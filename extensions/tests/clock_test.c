#include "../src/phoenix_clock.h"
static HANDLE out;
static unsigned failed;
static LONGLONG expected_rate;
static void say(const char *s) { DWORD n; WriteFile(out,s,lstrlenA(s),&n,NULL); }
static void check(BOOL ok,const char *s) {
    if(!ok) ++failed;
    say(ok?"PASS ":"FAIL "); say(s); say("\r\n");
}
static DWORD WINAPI worker(LPVOID unused) {
    unsigned i;
    LONGLONG t=0,r,previous=0;
    (void)unused;
    for(i=0;i<10000;i++) {
        if(!PhoenixClockRead(&t,&r) || t<previous || r!=expected_rate) return 1;
        previous=t;
    }
    return 0;
}
void WINAPI entry(void) {
    LONGLONG a=0,b=0,r=0;
    HANDLE threads[4];
    DWORD i,n=0,rc;
    BOOL ok;
    out=GetStdHandle(STD_OUTPUT_HANDLE);
    say("Operation Honey Bee monotonic clock 0.1\r\n");
    check(!PhoenixClockRead(NULL,&r) && GetLastError()==ERROR_INVALID_PARAMETER,"null parameter");
    check(!PhoenixClockRead(&r,&r) && GetLastError()==ERROR_INVALID_PARAMETER,"aliased outputs");
    ok=PhoenixClockRead(&a,&r) && r>0 && a>=0;
    check(ok,"counter available");
    if(!ok) ExitProcess(1);
    expected_rate=r;
    Sleep(150);
    ok=PhoenixClockRead(&b,&r) && b>a && r==expected_rate;
    check(ok,"elapsed time advances");
    check(ok && b-a>=(r >> 5) && b-a<=r*5,"150ms broad timing bound");
    for(i=0;i<4;i++) {
        threads[i]=CreateThread(NULL,0,worker,NULL,0,NULL);
        if(!threads[i]) break;
        ++n;
    }
    ok=n==4;
    for(i=0;i<n;i++) {
        if(WaitForSingleObject(threads[i],15000)!=WAIT_OBJECT_0 ||
           !GetExitCodeThread(threads[i],&rc) || rc!=0) ok=FALSE;
        CloseHandle(threads[i]);
    }
    check(ok,"four threads / 40000 monotonic reads");
    say(failed?"RESULT FAIL\r\n":"RESULT PASS\r\n");
    ExitProcess(failed?1:0);
}
