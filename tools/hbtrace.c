/* HB Lazarus: minimal NT 5.0 first-chance trace, no CRT dependency. */
#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
#include <psapi.h>

static HANDLE out;
static void str(const char *s) { DWORD n; WriteFile(out,s,lstrlenA(s),&n,0); }
static void hex(DWORD n) { char s[9]; int i; for(i=7;i>=0;i--){s[i]="0123456789ABCDEF"[n&15];n>>=4;}s[8]=0;str(s); }
static void field(const char *s,DWORD n) {str(s);hex(n);str(" ");}
static void end(void) {str("\r\n");FlushFileBuffers(out);}
static void image(HANDLE p,LPVOID base) {
 char path[1024]; DWORD n=GetMappedFileNameA(p,base,path,sizeof(path)-1);
 field("base=",(DWORD)(ULONG_PTR)base);
 if(n){path[n]=0;str(path);} else str("(unknown image)");
 end();
}
typedef struct { DWORD pid; HANDLE handle; BOOL first; } HB_PROC;
static HB_PROC ps[32];
static HB_PROC *proc(DWORD id) {int i;for(i=0;i<32;i++)if(ps[i].pid==id)return &ps[i];return 0;}
static HB_PROC *add(DWORD id,HANDLE h) {int i;for(i=0;i<32;i++)if(!ps[i].pid){ps[i].pid=id;ps[i].handle=h;ps[i].first=TRUE;return &ps[i];}return 0;}
void WINAPI entry(void) {
 STARTUPINFOA si; PROCESS_INFORMATION pi; DEBUG_EVENT ev; DWORD active=0,code=0,got=0;
 char cmd[512]="C:\\LO6\\program\\soffice.exe --headless --convert-to odt --outdir C:\\lotest C:\\lotest\\input.txt";
 ZeroMemory(&si,sizeof(si));si.cb=sizeof(si);ZeroMemory(&pi,sizeof(pi));
 out=CreateFileA("C:\\lotest\\hbtrace.txt",GENERIC_WRITE,FILE_SHARE_READ,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
 if(out==INVALID_HANDLE_VALUE) ExitProcess(2);
 str("HBTRACE 0.1: debug child tree, pass non-breakpoint exceptions through");end();
 if(!CreateProcessA(0,cmd,0,0,FALSE,DEBUG_PROCESS,0,"C:\\LO6\\program",&si,&pi)){
 field("CreateProcess failed=",GetLastError());end();CloseHandle(out);ExitProcess(3);
 }
 CloseHandle(pi.hThread);CloseHandle(pi.hProcess);
 do {
 DWORD status=DBG_CONTINUE; HB_PROC *p;
 if(!WaitForDebugEvent(&ev,60000)){field("WaitForDebugEvent error=",GetLastError());end();break;}
 p=proc(ev.dwProcessId);
 switch(ev.dwDebugEventCode){
 case CREATE_PROCESS_DEBUG_EVENT:
  active++;p=add(ev.dwProcessId,ev.u.CreateProcessInfo.hProcess);
  field("PROCESS pid=",ev.dwProcessId);image(ev.u.CreateProcessInfo.hProcess,ev.u.CreateProcessInfo.lpBaseOfImage);
  if(ev.u.CreateProcessInfo.hFile)CloseHandle(ev.u.CreateProcessInfo.hFile);break;
 case LOAD_DLL_DEBUG_EVENT:
  field("LOAD pid=",ev.dwProcessId);
  if(p)image(p->handle,ev.u.LoadDll.lpBaseOfDll);else end();
  if(ev.u.LoadDll.hFile)CloseHandle(ev.u.LoadDll.hFile);break;
 case EXCEPTION_DEBUG_EVENT: {
  EXCEPTION_RECORD *e=&ev.u.Exception.ExceptionRecord;
  field("EXCEPTION pid=",ev.dwProcessId);field("tid=",ev.dwThreadId);
  field("code=",e->ExceptionCode);field("first=",ev.u.Exception.dwFirstChance);field("addr=",(DWORD)(ULONG_PTR)e->ExceptionAddress);end();
  if(e->ExceptionCode==EXCEPTION_BREAKPOINT && p && p->first){p->first=FALSE;break;}
  status=DBG_EXCEPTION_NOT_HANDLED;
  if(p){
   HANDLE th=OpenThread(THREAD_GET_CONTEXT|THREAD_QUERY_INFORMATION,FALSE,ev.dwThreadId);
   CONTEXT c; DWORD stack[32]; SIZE_T nr=0; unsigned i;
   ZeroMemory(&c,sizeof(c));c.ContextFlags=CONTEXT_CONTROL|CONTEXT_INTEGER;
   if(th && GetThreadContext(th,&c)){
    field(" EIP=",c.Eip);field("ESP=",c.Esp);field("EBP=",c.Ebp);end();
    if(ReadProcessMemory(p->handle,(LPCVOID)(ULONG_PTR)c.Esp,stack,sizeof(stack),&nr)){
     str(" STACK ");for(i=0;i<nr/4;i++){hex(stack[i]);str(" ");}end();
    }
   }
   if(th)CloseHandle(th);
  }
  break;
 }
 case EXIT_PROCESS_DEBUG_EVENT:
  field("EXIT pid=",ev.dwProcessId);field("code=",ev.u.ExitProcess.dwExitCode);end();
  if(p)p->pid=0;
  if(active)active--;code=ev.u.ExitProcess.dwExitCode;break;
 default:break;
 }
 if(!ContinueDebugEvent(ev.dwProcessId,ev.dwThreadId,status)){field("Continue failed=",GetLastError());end();break;}
 got++;
 }while(active || !got);
 str("Trace finished");end();CloseHandle(out);ExitProcess(code);
}
