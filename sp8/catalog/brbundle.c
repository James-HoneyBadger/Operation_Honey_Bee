/* SPDX-License-Identifier: MIT
 * Experimental two-file, pinned bundle transaction; no system installs or scripts.
 * Builds with the existing Win2000 manifest and SHA-256 implementation.
 */
#define BRASSYN_PM_NO_MAIN
#include "brpkg.c"
#define DEST ROOT "\\bundle"
#define STAGE DEST ".NEW"
#define TOMB DEST ".DEL"
static const Package parts[]={
    {"bundle-a","1.0","FIRST.TXT",ABC},
    {"bundle-b","1.0","SECOND.TXT",EMPTY}
};
static const char *receipts[]={"PARTA.MFT","PARTB.MFT"};
static int bundle_state(const char *d,int partial){
    WIN32_FIND_DATAA fd;HANDLE h;char f[MAX_PATH];Package actual;
    unsigned i,seen=0,mask=0;int ok=1;
    if(strlen(d)>MAX_PATH-16||!dir(d))return 0;
    for(i=0;i<2;i++){
        sprintf(f,"%s\\%s",d,receipts[i]);
        if(!regular(f)||!brassyn_read_manifest(f,&actual)||!same(&actual,&parts[i]))return 0;
        sprintf(f,"%s\\%s",d,parts[i].payload);
        if(!absent(f)){if(!digest_ok(f,&parts[i]))return 0;mask|=1U<<i;}
        else if(!partial)return 0;
    }
    sprintf(f,"%s\\*",d);h=FindFirstFileA(f,&fd);
    if(h==INVALID_HANDLE_VALUE)return 0;
    do{
        if(!strcmp(fd.cFileName,".")||!strcmp(fd.cFileName,".."))continue;
        if(fd.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))ok=0;
        for(i=0;i<2;i++){
            if(!strcmp(fd.cFileName,receipts[i])){seen|=1U<<(i+2);break;}
            if(!strcmp(fd.cFileName,parts[i].payload)){seen|=1U<<i;break;}
        }
        if(i==2)ok=0;
    }while(FindNextFileA(h,&fd));
    if(GetLastError()!=ERROR_NO_MORE_FILES)ok=0;
    FindClose(h);return ok&&seen==(mask|12U);
}
static int free_bundle(void){return absent(DEST)&&absent(STAGE)&&absent(TOMB);}
static int bundle_stage(const char *source){
    char src[MAX_PATH],dst[CAP];unsigned i,made=0;
    if(!local_path(source,1,1)||!bundle_state(source,0)||!free_bundle()||
       !CreateDirectoryA(STAGE,NULL))return 0;
    for(i=0;i<2;i++){
        sprintf(src,"%s\\%s",source,parts[i].payload);child(dst,STAGE,parts[i].payload);
        if(!copy_new(src,dst))goto fail;
        made|=1U<<i;
        if(!digest_ok(dst,&parts[i]))goto fail;
        child(dst,STAGE,receipts[i]);
        if(!write_receipt(dst,&parts[i]))goto fail;
        made|=1U<<(i+2);
    }
    if(bundle_state(STAGE,0))return 1;
fail:
    for(i=0;i<2;i++){
        if(made&(1U<<i)){child(dst,STAGE,parts[i].payload);DeleteFileA(dst);}
        if(made&(1U<<(i+2))){child(dst,STAGE,receipts[i]);DeleteFileA(dst);}
    }
    RemoveDirectoryA(STAGE);return 0;
}
static int bundle_install(const char *source){return bundle_stage(source)&&MoveFileA(STAGE,DEST);}
static int bundle_cleanup(void){
    char f[CAP];unsigned i;
    if(!bundle_state(TOMB,1))return 0;
    for(i=0;i<2;i++){
        child(f,TOMB,parts[i].payload);
        if(!absent(f)&&!DeleteFileA(f))return 0;
    }
    /* Interruption while deleting receipts is quarantined for manual inspection. */
    for(i=0;i<2;i++){child(f,TOMB,receipts[i]);if(!DeleteFileA(f))return 0;}
    return RemoveDirectoryA(TOMB)!=0;
}
static int bundle_remove(void){
    return absent(STAGE)&&absent(TOMB)&&bundle_state(DEST,0)&&
           MoveFileA(DEST,TOMB)&&bundle_cleanup();
}
static int bundle_recover(void){
    if(!absent(DEST))return 0;
    if(absent(TOMB)&&bundle_state(STAGE,0))return MoveFileA(STAGE,DEST)!=0;
    if(absent(STAGE)&&bundle_state(TOMB,1))return bundle_cleanup();
    return 0;
}
static int bundle_selftest(void){
    char tmp[MAX_PATH],work[MAX_PATH];DWORD n;HANDLE h;int ok=0;OSVERSIONINFOA os;
    ZeroMemory(&os,sizeof os);os.dwOSVersionInfoSize=sizeof os;
    if(!GetVersionExA(&os)||os.dwMajorVersion!=5||os.dwMinorVersion!=0)return 0;
    n=GetTempPathA(sizeof tmp,tmp);
    if(!n||n>=sizeof tmp||!GetTempFileNameA(tmp,"bpb",0,work)||
       !DeleteFileA(work)||!CreateDirectoryA(work,NULL)||!SetCurrentDirectoryA(work))return 0;
    h=lock_root();if(h==INVALID_HANDLE_VALUE)return 0;
    if(!CreateDirectoryA("SRC",NULL)||!write_new("SRC\\FIRST.TXT","abc")||
       !write_receipt("SRC\\PARTA.MFT",&parts[0])||!write_receipt("SRC\\PARTB.MFT",&parts[1]))goto done;
    /* Missing or incorrect second payload cannot leave a partially installed package. */
    if(bundle_install("SRC")||!free_bundle()||!write_new("SRC\\SECOND.TXT","bad")||
       bundle_install("SRC")||!free_bundle()||!DeleteFileA("SRC\\SECOND.TXT")||
       !write_new("SRC\\SECOND.TXT",""))goto done;
    if(!write_new("SRC\\EXTRA.TXT","x")||bundle_install("SRC")||!free_bundle()||
       !DeleteFileA("SRC\\EXTRA.TXT"))goto done;
    if(!bundle_stage("SRC")||bundle_state(DEST,0)||bundle_install("SRC")||
       !bundle_recover()||!bundle_state(DEST,0)||bundle_install("SRC"))goto done;
    if(!write_new(DEST "\\USER.TXT","keep")||bundle_remove()||
       !regular(DEST "\\USER.TXT")||!DeleteFileA(DEST "\\USER.TXT"))goto done;
    if(!DeleteFileA(DEST "\\SECOND.TXT")||!write_new(DEST "\\SECOND.TXT","changed")||
       bundle_state(DEST,0)||bundle_remove()||!DeleteFileA(DEST "\\SECOND.TXT")||
       !write_new(DEST "\\SECOND.TXT",""))goto done;
    if(!MoveFileA(DEST,TOMB)||!DeleteFileA(TOMB "\\FIRST.TXT")||
       !write_new(TOMB "\\USER.TXT","keep")||bundle_recover()||
       !regular(TOMB "\\USER.TXT")||!DeleteFileA(TOMB "\\USER.TXT")||
       !bundle_recover()||!free_bundle())goto done;
    if(!bundle_install("SRC")||!bundle_state(DEST,0)||!bundle_remove()||!free_bundle())goto done;
    if(!CreateDirectoryA(STAGE,NULL)||!write_new(STAGE "\\UNKNOWN.TXT","keep")||
       bundle_recover()||!regular(STAGE "\\UNKNOWN.TXT")||
       !DeleteFileA(STAGE "\\UNKNOWN.TXT")||!RemoveDirectoryA(STAGE))goto done;
    ok=1;
done:
    CloseHandle(h);
    if(ok){
        DeleteFileA("SRC\\FIRST.TXT");DeleteFileA("SRC\\SECOND.TXT");
        DeleteFileA("SRC\\PARTA.MFT");DeleteFileA("SRC\\PARTB.MFT");RemoveDirectoryA("SRC");
        DeleteFileA(ROOT "\\LOCK.LCK");RemoveDirectoryA(ROOT);SetCurrentDirectoryA(tmp);RemoveDirectoryA(work);
    }
    return ok;
}
static void bundle_report(int ok){
    const char *s=ok?"SP8_BUNDLE_NATIVE_PASS\r\n":"SP8_BUNDLE_NATIVE_FAIL\r\n";
    DWORD n;HANDLE h=CreateFileA("COM1",GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
    if(h!=INVALID_HANDLE_VALUE){DCB d;ZeroMemory(&d,sizeof d);d.DCBlength=sizeof d;
        if(GetCommState(h,&d)){d.BaudRate=CBR_9600;d.ByteSize=8;d.Parity=NOPARITY;d.StopBits=ONESTOPBIT;SetCommState(h,&d);}
        WriteFile(h,s,(DWORD)strlen(s),&n,NULL);CloseHandle(h);}
    fputs(s,stdout);
}
#ifndef BRASSYN_BUNDLE_NO_MAIN
int main(int argc,char **argv){
    HANDLE h;int ok=0;
    if(argc==2&&!strcmp(argv[1],"--selftest")){ok=bundle_selftest();bundle_report(ok);return ok?0:1;}
    h=lock_root();if(h==INVALID_HANDLE_VALUE){puts("Unsafe working directory or package store locked");return 1;}
    if(argc==2&&!strcmp(argv[1],"list")){puts(bundle_state(DEST,0)?"bundle 1.0 installed":free_bundle()?"bundle 1.0 available":"bundle needs inspection");ok=1;}
    else if(argc==2&&!strcmp(argv[1],"verify"))ok=bundle_state(DEST,0);
    else if(argc==4&&!strcmp(argv[1],"install")&&!strcmp(argv[3],"--confirm"))ok=bundle_install(argv[2]);
    else if(argc==3&&!strcmp(argv[2],"--confirm")){
        if(!strcmp(argv[1],"remove"))ok=bundle_remove();
        else if(!strcmp(argv[1],"recover"))ok=bundle_recover();
    }else puts("Usage: brbundle list | install SOURCE_DIR --confirm | verify | remove --confirm | recover --confirm");
    CloseHandle(h);puts(ok?"OK":"REFUSED OR FAILED");return ok?0:1;
}

#endif
