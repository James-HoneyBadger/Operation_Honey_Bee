/* SPDX-License-Identifier: MIT
 * QA only: real filesystem faults on a dedicated labeled disposable FAT volume.
 * Never run on a production disk. The test will temporarily fill this volume.
 */
#define BRASSYN_MULTI_NO_MAIN
#include "brmulti.c"
static void evidence(const char *s){
    DWORD n; HANDLE h=CreateFileA("COM1",GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
    if(h!=INVALID_HANDLE_VALUE){DCB d;ZeroMemory(&d,sizeof d);d.DCBlength=sizeof d;
        if(GetCommState(h,&d)){d.BaudRate=CBR_9600;d.ByteSize=8;d.Parity=NOPARITY;d.StopBits=ONESTOPBIT;SetCommState(h,&d);}
        WriteFile(h,s,(DWORD)strlen(s),&n,NULL);WriteFile(h,"\r\n",2,&n,NULL);CloseHandle(h);}
    puts(s);fflush(stdout);
}
static int volume(char root[4],char demo[MAX_PATH],char notes[MAX_PATH]){
    char r[4]="A:\\",label[64],fs[64];DWORD serial,maxcomp,flags;int found=0,cd=0;
    for(r[0]='C';r[0]<='Z';r[0]++){
        if(GetDriveTypeA(r)==DRIVE_FIXED &&
           GetVolumeInformationA(r,label,sizeof label,&serial,&maxcomp,&flags,fs,sizeof fs)&&
           !strcmp(label,"BSP8FAULT")&&!strcmp(fs,"FAT")&&serial==0x491c09dbUL){
            if(found++)return 0;
            strcpy(root,r);
        }
        if(!cd&&GetDriveTypeA(r)==DRIVE_CDROM){
            sprintf(demo,"%sDEMO",r);sprintf(notes,"%sNOTES",r);
            if(dir(demo)&&dir(notes))cd=1;
        }
    }
    return found==1&&cd;
}
static int free_clusters(const char *r,DWORD *freec,DWORD *cluster){
    DWORD spc,bps,total;
    if(!GetDiskFreeSpaceA(r,&spc,&bps,freec,&total)||!spc||!bps||!total)return 0;
    *cluster=spc*bps;return *cluster<=65536&&total<100000;
}
static int pressure(const char *r,const MultiPin *a,const char *src){
    static char zero[65536];DWORD f,c,w,i,e;HANDLE h;int ok=0;
    if(!free_clusters(r,&f,&c)||f<4)return 0;
    h=CreateFileA("FILL.BIN",GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(h==INVALID_HANDLE_VALUE)return 0;
    for(i=0;i<f;i++)if(!WriteFile(h,zero,c,&w,NULL)||w!=c)goto done;
    if(!FlushFileBuffers(h)||!free_clusters(r,&f,&c)||f!=0)goto done;
    if(WriteFile(h,zero,c,&w,NULL))goto done;
    e=GetLastError();if(e!=ERROR_DISK_FULL&&e!=ERROR_HANDLE_DISK_FULL)goto done;
    evidence("SP8_FAULT_REAL_DISK_FULL");
    if(SetFilePointer(h,-(LONG)c,NULL,FILE_END)==INVALID_SET_FILE_POINTER||!SetEndOfFile(h)||!FlushFileBuffers(h)||
       !free_clusters(r,&f,&c)||f!=1)goto done;
    if(multi_install(a,src)||!multi_free(a))goto done;
    evidence("SP8_FAULT_DISK_FULL_ROLLBACK");
    ok=1;
done:
    CloseHandle(h);if(!DeleteFileA("FILL.BIN"))ok=0;
    return ok&&multi_install(a,src)&&multi_verify(a)&&multi_remove(a)&&multi_free(a);
}
static int denial(const MultiPin *a,const MultiPin *b,const char *src,const char *other){
    char d[CAP],t[CAP],f[CAP];HANDLE h;DWORD e;
    if(!multi_install(a,src)||!multi_install(b,other))return 0;
    multi_path(d,a,"");multi_path(t,a,".DEL");child(f,d,"THIRD.TXT");
    h=CreateFileA(f,GENERIC_READ,0,NULL,OPEN_EXISTING,0,NULL);
    if(h==INVALID_HANDLE_VALUE)return 0;
    if(multi_remove(a)){CloseHandle(h);return 0;}CloseHandle(h);
    if(!multi_verify(a)||!multi_verify(b))return 0;
    evidence("SP8_FAULT_SHARING_REFUSAL");
    if(!SetFileAttributesA(f,FILE_ATTRIBUTE_READONLY))return 0;
    if(DeleteFileA(f))return 0;
    e=GetLastError();if(e!=ERROR_ACCESS_DENIED)return 0;
    if(multi_remove(a)||!absent(d))return 0;
    child(f,t,"THIRD.TXT");
    if(!regular(f)||!multi_hash(f,HELLO_SHA)||!multi_verify(b))return 0;
    evidence("SP8_FAULT_ACCESS_DENIED_PARTIAL_TOMB");
    if(!SetFileAttributesA(f,FILE_ATTRIBUTE_NORMAL)||!multi_recover(a)||!multi_free(a)||!multi_verify(b)||
       !multi_remove(b)||!multi_free(b))return 0;
    evidence("SP8_FAULT_ACCESS_DENIED_RECOVERED");
    return 1;
}
int main(int argc,char **argv){
    const MultiPin *a=&multi_catalog[0],*b=&multi_catalog[1];char r[4],demo[MAX_PATH],notes[MAX_PATH],d[CAP],t[CAP],f[CAP];HANDLE lock;int ok=0;
    OSVERSIONINFOA os;ZeroMemory(&os,sizeof os);os.dwOSVersionInfoSize=sizeof os;
    if(argc!=2||!GetVersionExA(&os)||os.dwMajorVersion!=5||os.dwMinorVersion!=0||!volume(r,demo,notes)||!SetCurrentDirectoryA(r))goto fail;
    if(!strcmp(argv[1],"prepare")){
        if(!CreateDirectoryA("BRFAULT",NULL))goto fail;
    }else if(strcmp(argv[1],"resume"))goto fail;
    if(!SetCurrentDirectoryA("BRFAULT"))goto fail;
    lock=lock_root();if(lock==INVALID_HANDLE_VALUE)goto fail;
    if(!strcmp(argv[1],"prepare")){
        if(!pressure(r,a,demo)||!denial(a,b,demo,notes))goto done;
        if(!multi_stage(a,demo)||!multi_install(b,notes))goto done;
        multi_path(d,b,"");multi_path(t,b,".DEL");child(f,t,"README.TXT");
        if(!MoveFileA(d,t)||!DeleteFileA(f))goto done;
        ok=1;CloseHandle(lock);
        evidence("SP8_FAULT_CRASH_READY");Sleep(INFINITE);
    }else{
        if(!multi_recover(a)||!multi_verify(a)||!multi_recover(b)||!multi_free(b)||!multi_verify(a)||
           !multi_remove(a)||!multi_free(a))goto done;
        ok=1;evidence("SP8_FAULT_POST_CRASH_RECOVERED");
    }
done:CloseHandle(lock);
fail:if(!ok)evidence("SP8_FAULT_FAIL");return ok?0:1;
}
