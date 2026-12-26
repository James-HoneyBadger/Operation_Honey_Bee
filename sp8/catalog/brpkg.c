/* SPDX-License-Identifier: MIT
 * SP8 native bounded package transaction prototype. No execution or system changes.
 * Only two original, pinned single-file fixtures are accepted.
 */
#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "manifest.h"
#define ROOT "BSP8PKG"
#define RECEIPT "PACKAGE.MFT"
#define CAP 160
#define ABC "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
#define EMPTY "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"
static const Package approved[]={{"fixture","1.0","GOOD.TXT",ABC},{"empty","1.0","EMPTY.TXT",EMPTY}};
static const Package *lookup(const char *id){
    unsigned i;for(i=0;i<sizeof approved/sizeof approved[0];i++)if(!strcmp(id,approved[i].id))return &approved[i];
    return NULL;
}
static int same(const Package *a,const Package *b){
    return !strcmp(a->id,b->id)&&!strcmp(a->version,b->version)&&!strcmp(a->payload,b->payload)&&!strcmp(a->sha,b->sha);
}
static int absent(const char *p){
    DWORD a=GetFileAttributesA(p),e;
    if(a!=INVALID_FILE_ATTRIBUTES)return 0;
    e=GetLastError();return e==ERROR_FILE_NOT_FOUND||e==ERROR_PATH_NOT_FOUND;
}
static int regular(const char *p){
    DWORD a=GetFileAttributesA(p);
    return a!=INVALID_FILE_ATTRIBUTES&&!(a&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT));
}
static int dir(const char *p){
    DWORD a=GetFileAttributesA(p);
    return a!=INVALID_FILE_ATTRIBUTES&&(a&FILE_ATTRIBUTE_DIRECTORY)&&!(a&FILE_ATTRIBUTE_REPARSE_POINT);
}
/* Explicit local media only. Reject reparse ancestors, device paths, streams.
 * This is not a defence against a hostile process with write access to the private workspace. */
static int local_path(const char *input,int isdir,int cdok){
    char path[MAX_PATH],root[4],*p;DWORD n,drive;
    n=GetFullPathNameA(input,sizeof path,path,NULL);
    if(n<4||n>=sizeof path||path[1]!=':'||path[2]!='\\'||strchr(path+2,':'))return 0;
    root[0]=path[0];root[1]=':';root[2]='\\';root[3]=0;
    drive=GetDriveTypeA(root);if(drive!=DRIVE_FIXED&&!(cdok&&drive==DRIVE_CDROM))return 0;
    for(p=path+3;*p;p++)if(*p=='\\'){*p=0;if(!dir(path))return 0;*p='\\';}
    return isdir?dir(path):regular(path);
}
static HANDLE lock_root(void){
    HANDLE h;BY_HANDLE_FILE_INFORMATION info;
    if(!local_path(".",1,0))return INVALID_HANDLE_VALUE;
    if(absent(ROOT)&&!CreateDirectoryA(ROOT,NULL))return INVALID_HANDLE_VALUE;
    if(!dir(ROOT))return INVALID_HANDLE_VALUE;
    if(!absent(ROOT "\\LOCK.LCK")&&!regular(ROOT "\\LOCK.LCK"))return INVALID_HANDLE_VALUE;
    h=CreateFileA(ROOT "\\LOCK.LCK",GENERIC_READ|GENERIC_WRITE,0,NULL,OPEN_ALWAYS,FILE_FLAG_OPEN_REPARSE_POINT,NULL);
    if(h!=INVALID_HANDLE_VALUE&&(!GetFileInformationByHandle(h,&info)||
      (info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))||
      info.nNumberOfLinks!=1||info.nFileSizeHigh||info.nFileSizeLow)){CloseHandle(h);return INVALID_HANDLE_VALUE;}
    return h;
}
static void path(char out[CAP],const Package *p,const char *suffix){sprintf(out,ROOT "\\%s%s",p->id,suffix);}
static void child(char out[CAP],const char *d,const char *name){sprintf(out,"%s\\%s",d,name);}
static int digest_ok(const char *file,const Package *p){
    char h[65];return regular(file)&&brassyn_sha256_file(file,h)&&!strcmp(h,p->sha);
}
static int write_new(const char *file,const char *s){
    DWORD n=0,len=(DWORD)strlen(s);int ok;
    HANDLE h=CreateFileA(file,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(h==INVALID_HANDLE_VALUE)return 0;
    ok=WriteFile(h,s,len,&n,NULL)&&n==len&&FlushFileBuffers(h);
    if(!CloseHandle(h))ok=0;
    if(!ok)DeleteFileA(file);
    return ok;
}
static int write_receipt(const char *file,const Package *p){
    char data[256];sprintf(data,"BRASSYN-PACKAGE-1\r\nid=%s\r\nversion=%s\r\npayload=%s\r\nsha256=%s\r\n",p->id,p->version,p->payload,p->sha);
    return write_new(file,data);
}
static int copy_new(const char *src,const char *dst){
    HANDLE in,out;DWORD n,w,total=0;char b[4096];int ok=1;BY_HANDLE_FILE_INFORMATION i;
    if(!local_path(src,0,1))return 0;
    in=CreateFileA(src,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,NULL);
    if(in==INVALID_HANDLE_VALUE)return 0;
    if(!GetFileInformationByHandle(in,&i)||(i.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))||i.nFileSizeHigh||i.nFileSizeLow>16777216UL){CloseHandle(in);return 0;}
    out=CreateFileA(dst,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(out==INVALID_HANDLE_VALUE){CloseHandle(in);return 0;}
    for(;;){
        if(!ReadFile(in,b,sizeof b,&n,NULL)){ok=0;break;}
        if(!n)break;
        if(n>16777216UL-total||!WriteFile(out,b,n,&w,NULL)||w!=n){ok=0;break;}
        total+=n;
    }
    if(!FlushFileBuffers(out))ok=0;
    if(!CloseHandle(out))ok=0;
    CloseHandle(in);if(!ok)DeleteFileA(dst);return ok;
}
static int owned(const char *d,const Package *p){
    char m[CAP],f[CAP];Package actual;WIN32_FIND_DATAA fd;HANDLE h;int count=0,ok=1;
    if(!dir(d))return 0;
    child(m,d,RECEIPT);child(f,d,p->payload);
    if(!regular(m)||!brassyn_read_manifest(m,&actual)||!same(&actual,p)||!digest_ok(f,p))return 0;
    child(m,d,"*");h=FindFirstFileA(m,&fd);if(h==INVALID_HANDLE_VALUE)return 0;
    do{
        if(!strcmp(fd.cFileName,".")||!strcmp(fd.cFileName,".."))continue;
        if(strcmp(fd.cFileName,RECEIPT)&&strcmp(fd.cFileName,p->payload))ok=0;
        if(fd.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))ok=0;
        count++;
    }while(FindNextFileA(h,&fd));
    if(GetLastError()!=ERROR_NO_MORE_FILES)ok=0;
    FindClose(h);return ok&&count==2;
}
static int verify(const Package *p){
    char d[CAP];path(d,p,"");return owned(d,p);
}
static int any(const Package *p){
    char d[CAP];path(d,p,"");if(!absent(d))return 1;path(d,p,".NEW");if(!absent(d))return 1;path(d,p,".DEL");return !absent(d);
}
static int dependency(const Package *p){return p!=&approved[1]||verify(&approved[0]);}
static int removable(const Package *p){return p!=&approved[0]||!any(&approved[1]);}
static int stage(const Package *p,const char *source){
    char d[CAP],m[CAP],f[CAP];
    if(any(p)||!dependency(p))return 0;
    path(d,p,".NEW");if(!CreateDirectoryA(d,NULL))return 0;
    child(m,d,RECEIPT);child(f,d,p->payload);
    if(copy_new(source,f)&&digest_ok(f,p)&&write_receipt(m,p)&&owned(d,p))return 1;
    /* Fresh stage contains only our own created files. Unknown additions are never recursively removed. */
    if(regular(f))DeleteFileA(f);
    if(regular(m))DeleteFileA(m);
    RemoveDirectoryA(d);return 0;
}
static int install(const Package *p,const char *source){
    char newp[CAP],dest[CAP];if(!stage(p,source))return 0;
    path(newp,p,".NEW");path(dest,p,"");return MoveFileA(newp,dest)!=0;
}
/* Resume a removal interrupted after its owned payload was deleted.
 * Only a verified pinned receipt may remain; unknown files prevent recovery. */
static int receipt_only(const char *d,const Package *p){
    char m[CAP],f[CAP];Package actual;WIN32_FIND_DATAA fd;HANDLE h;int n=0,ok=1;
    if(!dir(d))return 0;
    child(m,d,RECEIPT);child(f,d,p->payload);
    if(!absent(f)||!regular(m)||!brassyn_read_manifest(m,&actual)||!same(&actual,p))return 0;
    child(m,d,"*");h=FindFirstFileA(m,&fd);if(h==INVALID_HANDLE_VALUE)return 0;
    do{
        if(!strcmp(fd.cFileName,".")||!strcmp(fd.cFileName,".."))continue;
        if(strcmp(fd.cFileName,RECEIPT)||(fd.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT)))ok=0;
        n++;
    }while(FindNextFileA(h,&fd));
    if(GetLastError()!=ERROR_NO_MORE_FILES)ok=0;
    FindClose(h);return ok&&n==1;
}
static int cleanup(const char *d,const Package *p){
    char f[CAP],m[CAP];
    int full=owned(d,p);
    if(!full&&!receipt_only(d,p))return 0;
    child(f,d,p->payload);child(m,d,RECEIPT);
    if((full&&!DeleteFileA(f))||!DeleteFileA(m))return 0;
    return RemoveDirectoryA(d)!=0;
}
static int remove_pkg(const Package *p){
    char d[CAP],tomb[CAP],newp[CAP];path(d,p,"");path(tomb,p,".DEL");path(newp,p,".NEW");
    if(!removable(p)||!absent(tomb)||!absent(newp)||!owned(d,p))return 0;
    return MoveFileA(d,tomb)&&cleanup(tomb,p);
}
static int recover(const Package *p){
    char d[CAP],n[CAP],t[CAP];path(d,p,"");path(n,p,".NEW");path(t,p,".DEL");
    if(!absent(d))return 0;
    if(absent(t)&&owned(n,p)&&dependency(p))return MoveFileA(n,d)!=0;
    if(absent(n)&&removable(p)&&(owned(t,p)||receipt_only(t,p)))return cleanup(t,p);
    return 0; /* incomplete/ambiguous stages are quarantined, never recursively deleted */
}
static int install_manifest(const char *manifest,const char *source){
    Package m;const Package *p;const char *base=source,*s;
    if(!local_path(manifest,0,1)||!brassyn_read_manifest(manifest,&m)||(p=lookup(m.id))==NULL||!same(&m,p))return 0;
    for(s=source;*s;s++)if(*s=='\\'||*s=='/')base=s+1;
    return !lstrcmpiA(base,p->payload)&&install(p,source);
}
static void serial(int ok){
    const char *line=ok?"SP8_PM_NATIVE_PASS\r\n":"SP8_PM_NATIVE_FAIL\r\n";DWORD n;
    HANDLE h=CreateFileA("COM1",GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
    if(h!=INVALID_HANDLE_VALUE){DCB d;ZeroMemory(&d,sizeof d);d.DCBlength=sizeof d;
        if(GetCommState(h,&d)){d.BaudRate=CBR_9600;d.ByteSize=8;d.Parity=NOPARITY;d.StopBits=ONESTOPBIT;SetCommState(h,&d);}
        WriteFile(h,line,(DWORD)strlen(line),&n,NULL);CloseHandle(h);}
    fputs(line,stdout);
}
static int selftest(void){
    char tmp[MAX_PATH],work[MAX_PATH],p[CAP],f[CAP];DWORD n;HANDLE lock;int ok=0;OSVERSIONINFOA os;
    ZeroMemory(&os,sizeof os);os.dwOSVersionInfoSize=sizeof os;
    if(!GetVersionExA(&os)||os.dwMajorVersion!=5||os.dwMinorVersion!=0)return 0;
    n=GetTempPathA(sizeof tmp,tmp);if(!n||n>=sizeof tmp||!GetTempFileNameA(tmp,"bpm",0,work)||!DeleteFileA(work)||!CreateDirectoryA(work,NULL)||!SetCurrentDirectoryA(work))return 0;
    lock=lock_root();if(lock==INVALID_HANDLE_VALUE)return 0;
    {HANDLE contender=lock_root();if(contender!=INVALID_HANDLE_VALUE){CloseHandle(contender);goto done;}}
    if(!write_new("GOOD.TXT","abc")||!write_new("EMPTY.TXT","")||!CreateDirectoryA("BAD",NULL)||!write_new("BAD\\GOOD.TXT","wrong")||
       !write_receipt("A.MFT",&approved[0])||!write_receipt("B.MFT",&approved[1])||!write_new("BAD.MFT","invalid"))goto done;
    if(install_manifest("BAD.MFT","GOOD.TXT")||install_manifest("A.MFT","BAD\\GOOD.TXT")||any(&approved[0])||
       install_manifest("B.MFT","EMPTY.TXT")||any(&approved[1]))goto done;
    if(!stage(&approved[0],"GOOD.TXT")||install_manifest("A.MFT","GOOD.TXT")||verify(&approved[0])||
       !recover(&approved[0])||!verify(&approved[0])||install_manifest("A.MFT","GOOD.TXT"))goto done;
    if(!install_manifest("B.MFT","EMPTY.TXT")||!verify(&approved[1])||remove_pkg(&approved[0]))goto done;
    path(p,&approved[1],"");child(f,p,"EXTRA.TXT");
    if(!write_new(f,"user file")||remove_pkg(&approved[1])||!regular(f)||!DeleteFileA(f))goto done;
    path(p,&approved[1],"");child(f,p,approved[1].payload);
    if(!DeleteFileA(f)||!write_new(f,"tampered")||verify(&approved[1])||remove_pkg(&approved[1])||!DeleteFileA(f)||!write_new(f,""))goto done;
    path(p,&approved[1],"");child(f,ROOT,"empty.DEL");
    if(!MoveFileA(p,f)||!recover(&approved[1])||any(&approved[1])||!remove_pkg(&approved[0])||any(&approved[0]))goto done;
    if(!install_manifest("A.MFT","GOOD.TXT")||!verify(&approved[0])||!remove_pkg(&approved[0]))goto done;
    /* Simulate interrupted removal with a pinned receipt but no payload. */
    if(!install_manifest("A.MFT","GOOD.TXT"))goto done;
    path(p,&approved[0],"");path(f,&approved[0],".DEL");
    if(!MoveFileA(p,f))goto done;
    path(p,&approved[0],".DEL");child(f,p,approved[0].payload);
    if(!DeleteFileA(f))goto done;
    child(f,p,"USER.TXT");
    if(!write_new(f,"keep")||recover(&approved[0])||!regular(f)||!DeleteFileA(f)||
       !recover(&approved[0])||any(&approved[0]))goto done;
    /* Incomplete stage refused, left intact. */
    path(p,&approved[0],".NEW");if(!CreateDirectoryA(p,NULL)||recover(&approved[0])||!dir(p)||!RemoveDirectoryA(p))goto done;
    ok=1;
done:
    CloseHandle(lock);
    if(ok){DeleteFileA("GOOD.TXT");DeleteFileA("EMPTY.TXT");DeleteFileA("BAD\\GOOD.TXT");RemoveDirectoryA("BAD");
       DeleteFileA("A.MFT");DeleteFileA("B.MFT");DeleteFileA("BAD.MFT");DeleteFileA(ROOT "\\LOCK.LCK");RemoveDirectoryA(ROOT);SetCurrentDirectoryA(tmp);RemoveDirectoryA(work);}
    return ok;
}
#ifndef BRASSYN_PM_NO_MAIN
int main(int argc,char **argv){
    HANDLE h;const Package *p=NULL;int ok=0;
    if(argc==2&&!strcmp(argv[1],"--selftest")){ok=selftest();serial(ok);return ok?0:1;}
    h=lock_root();if(h==INVALID_HANDLE_VALUE){puts("Unsafe working directory or package store locked");return 1;}
    if(argc==2&&!strcmp(argv[1],"list")){unsigned i;for(i=0;i<2;i++)printf("%s %s %s\n",approved[i].id,approved[i].version,verify(&approved[i])?"installed":any(&approved[i])?"needs inspection":"available");ok=1;}
    else if(argc==5&&!strcmp(argv[1],"install")&&!strcmp(argv[4],"--confirm"))ok=install_manifest(argv[2],argv[3]);
    else if(argc>=3&&(p=lookup(argv[2]))!=NULL){
       if(argc==3&&!strcmp(argv[1],"verify"))ok=verify(p);
       else if(argc==4&&!strcmp(argv[3],"--confirm")){if(!strcmp(argv[1],"remove"))ok=remove_pkg(p);else if(!strcmp(argv[1],"recover"))ok=recover(p);}
    }
    else puts("Usage: brpkg list | install MANIFEST PAYLOAD --confirm | verify ID | remove ID --confirm | recover ID --confirm");
    CloseHandle(h);puts(ok?"OK":"REFUSED OR FAILED");return ok?0:1;
}
#endif
