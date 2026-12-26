/* SPDX-License-Identifier: MIT
 * Brassyn SP8 research: single-package, offline transaction proof.
 * Original code; not a general installer. NT 5.0 x86.
 */
#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
#include <stdio.h>
#include <string.h>

#define PAYLOAD "Brassyn SP8 offline package fixture\r\n"
#define DIR "BrassynFixture"
#define FILEPATH DIR "\\README.TXT"
#define STAGED DIR "\\README.NEW"

/* Work only under a local fixed drive directory with no reparse ancestors.
 * Caller must choose a private, non-shared test working directory. */
static int safe_cwd(void) {
    char path[MAX_PATH], *p;
    DWORD n=GetCurrentDirectoryA(sizeof path,path), a;
    if(n<4 || n>=sizeof path || path[1]!=':' || path[2]!='\\') return 0;
    {
        char root[4]={path[0],':','\\',0};
        if(GetDriveTypeA(root)!=DRIVE_FIXED) return 0;
    }
    for(p=path+3;;p++) {
        if(*p=='\\' || !*p) {
            char c=*p; *p=0; a=GetFileAttributesA(path); *p=c;
            if(a==INVALID_FILE_ATTRIBUTES || !(a&FILE_ATTRIBUTE_DIRECTORY) ||
                 (a&FILE_ATTRIBUTE_REPARSE_POINT)) return 0;
            if(!c) break;
        }
    }
    return 1;
}
static int absent(const char *p) {
    DWORD a=GetFileAttributesA(p);
    return a==INVALID_FILE_ATTRIBUTES &&
        (GetLastError()==ERROR_FILE_NOT_FOUND || GetLastError()==ERROR_PATH_NOT_FOUND);
}
static int safe_dir(void) {
    DWORD a=GetFileAttributesA(DIR);
    return a!=INVALID_FILE_ATTRIBUTES && (a&FILE_ATTRIBUTE_DIRECTORY) &&
           !(a&FILE_ATTRIBUTE_REPARSE_POINT);
}
static int exact(const char *path) {
    HANDLE h; DWORD a,n=0; char b[sizeof PAYLOAD];
    a=GetFileAttributesA(path);
    if(a==INVALID_FILE_ATTRIBUTES || (a&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))) return 0;
    h=CreateFileA(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,NULL);
    if(h==INVALID_HANDLE_VALUE) return 0;
    a=ReadFile(h,b,sizeof b,&n,NULL);
    CloseHandle(h);
    return a && n==sizeof PAYLOAD-1 && !memcmp(b,PAYLOAD,n);
}
static int install(const char *source) {
    HANDLE h; DWORD n=0; int ok;
    if(!safe_cwd() || !exact(source) || !absent(DIR)) return 0;
    if(!CreateDirectoryA(DIR,NULL)) return 0;
    h=CreateFileA(STAGED,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(h==INVALID_HANDLE_VALUE) {RemoveDirectoryA(DIR);return 0;}
    ok=WriteFile(h,PAYLOAD,sizeof PAYLOAD-1,&n,NULL) && n==sizeof PAYLOAD-1 && FlushFileBuffers(h);
    if(!CloseHandle(h)) ok=0;
    if(ok && exact(STAGED) && MoveFileA(STAGED,FILEPATH)) return 1;
    DeleteFileA(STAGED);
    RemoveDirectoryA(DIR);
    return 0;
}
static int verify(void) {
    return safe_cwd() && safe_dir() && exact(FILEPATH) && absent(STAGED);
}
static int remove_fixture(void) {
    WIN32_FIND_DATAA f; HANDLE h; int extra=0, found=0, ok;
    if(!verify()) return 0;
    h=FindFirstFileA(DIR "\\*",&f);
    if(h==INVALID_HANDLE_VALUE) return 0;
    do {
        if(!strcmp(f.cFileName,"README.TXT")) found++;
        else if(strcmp(f.cFileName,".") && strcmp(f.cFileName,"..")) extra=1;
    } while(FindNextFileA(h,&f));
    ok=GetLastError()==ERROR_NO_MORE_FILES;
    FindClose(h);
    if(!ok || extra || found!=1) return 0;
    if(!DeleteFileA(FILEPATH)) return 0;
    return RemoveDirectoryA(DIR)!=0;
}
static int write_new(const char *path,const char *data) {
    DWORD n=0; size_t len=strlen(data);
    HANDLE h=CreateFileA(path,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    int ok;
    if(h==INVALID_HANDLE_VALUE) return 0;
    ok=WriteFile(h,data,(DWORD)len,&n,NULL) && n==len && FlushFileBuffers(h);
    if(!CloseHandle(h)) ok=0;
    return ok;
}
static void serial(const char *line) {
    HANDLE h=CreateFileA("COM1",GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
    DWORD n;
    if(h!=INVALID_HANDLE_VALUE) { DCB d;
        ZeroMemory(&d,sizeof d); d.DCBlength=sizeof d;
        if(GetCommState(h,&d)) {d.BaudRate=CBR_9600;d.ByteSize=8;d.Parity=NOPARITY;d.StopBits=ONESTOPBIT;SetCommState(h,&d);}
        WriteFile(h,line,(DWORD)strlen(line),&n,NULL);CloseHandle(h);
    }
    fputs(line,stdout);
}
static int selftest(void) {
    char temp[MAX_PATH], work[MAX_PATH]; DWORD n;
    int ok=0; OSVERSIONINFOA os;
    ZeroMemory(&os,sizeof os); os.dwOSVersionInfoSize=sizeof os;
    if(!GetVersionExA(&os) || os.dwMajorVersion!=5 || os.dwMinorVersion!=0) return 0;
    n=GetTempPathA(sizeof temp,temp);
    if(!n || n>=sizeof temp || !SetCurrentDirectoryA(temp) || !safe_cwd()) return 0;
    if(!GetTempFileNameA(temp,"bsp",0,work) || !DeleteFileA(work) ||
       !CreateDirectoryA(work,NULL) || !SetCurrentDirectoryA(work)) return 0;
    /* Fixture test directory is fresh and retained on failure for inspection. */
    if(!write_new("GOOD.TXT",PAYLOAD) || !write_new("BAD.TXT","wrong\r\n")) goto done;
    if(install("BAD.TXT") || !absent(DIR) || !install("GOOD.TXT") ||
       !verify() || install("GOOD.TXT")) goto done;
    if(!write_new(DIR "\\USER.TXT","user file\r\n") || remove_fixture() ||
       !exact(FILEPATH) || !DeleteFileA(DIR "\\USER.TXT")) goto done;
    if(!remove_fixture() || !absent(DIR) || !install("GOOD.TXT") ||
       !verify() || !remove_fixture() || !absent(DIR)) goto done;
    ok=1;
done:
    if(ok) {DeleteFileA("GOOD.TXT");DeleteFileA("BAD.TXT");
        SetCurrentDirectoryA(temp);RemoveDirectoryA(work);}
    return ok;
}
int main(int argc,char **argv) {
    int ok=0;
    if(argc==2 && !strcmp(argv[1],"--selftest")) {
        ok=selftest();serial(ok?"SP8_FIXTURE_NATIVE_PASS\r\n":"SP8_FIXTURE_NATIVE_FAIL\r\n");return ok?0:1;
    }
    if(argc==2 && !strcmp(argv[1],"list")) {
        if(!safe_cwd()) return 1;
        printf("fixture 1.0 %s\n",verify()?"installed":absent(DIR)?"available":"unexpected state");return 0;
    }
    if(argc==2 && !strcmp(argv[1],"info")) {
        puts("fixture 1.0; synthetic MIT text; no dependencies; local only");return 0;
    }
    if(argc==4 && !strcmp(argv[1],"install") && !strcmp(argv[3],"--confirm")) ok=install(argv[2]);
    else if(argc==2 && !strcmp(argv[1],"verify")) ok=verify();
    else if(argc==3 && !strcmp(argv[1],"remove") && !strcmp(argv[2],"--confirm")) ok=remove_fixture();
    else {puts("Usage: fixture list | info | install SOURCE --confirm | verify | remove --confirm");return 2;}
    puts(ok?"OK":"REFUSED OR FAILED");return ok?0:1;
}
