/* SPDX-License-Identifier: MIT
 * SP8 research: bounded manifest-driven offline multi-file transactions.
 * Trust comes from an independently pinned catalog, not from package media.
 */
#ifndef BRASSYN_MULTI_EMBEDDED
#define BRASSYN_PM_NO_MAIN
#include "brpkg.c"
#endif
#define MULTI_MAX 16
#define MULTI_RECEIPT "BUNDLE.MFT"
#define HELLO_SHA "2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824"
#define DEMO_MANIFEST "BRASSYN-BUNDLE-2\nid=multi-demo\nversion=1.0\ncount=3\nfile=FIRST.TXT|" ABC "\nfile=SECOND.TXT|" EMPTY "\nfile=THIRD.TXT|" HELLO_SHA "\n"
#define NOTES_MANIFEST "BRASSYN-BUNDLE-2\nid=multi-notes\nversion=1.0\ncount=1\nfile=README.TXT|" HELLO_SHA "\n"
typedef struct {char name[13],sha[65];} MultiFile;
typedef struct {char id[32],version[16];unsigned count;MultiFile files[MULTI_MAX];} Multi;
typedef struct {const char *id,*version,*pin;} MultiPin;
static const MultiPin multi_catalog[]={
    {"multi-demo","1.0","d2471930d16743357f912305773b04ca59983e12ddf5f8bc1588ebf5f4705143"},
    {"multi-notes","1.0","8be49f069a98d089d44a7d58df33679387f23b8ba6387737e9429ce3c2780b55"}
};
#define MULTI_CATALOG_COUNT (sizeof multi_catalog/sizeof multi_catalog[0])
static int multi_alnum(char c){return (c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9');}
static int multi_token(const char *s,int dots){
    size_t i,n=strlen(s);
    if(!n||!multi_alnum(s[0])||!multi_alnum(s[n-1])||strstr(s,".."))return 0;
    for(i=0;i<n;i++)if(!multi_alnum(s[i])&&s[i]!='-'&&s[i]!='_'&&!(dots&&s[i]=='.'))return 0;
    return 1;
}
static int multi_name(const char *s){
    char base[9];size_t i,b=strcspn(s,"."),n=strlen(s);
    if(b<1||b>8||n<=b+1||n>b+4||s[b]!='.'||!strcmp(s,MULTI_RECEIPT))return 0;
    for(i=0;i<n;i++)if(i!=b&&!((s[i]>='A'&&s[i]<='Z')||(s[i]>='0'&&s[i]<='9')||s[i]=='_'||s[i]=='-'))return 0;
    memcpy(base,s,b);base[b]=0;
    if(!strcmp(base,"CON")||!strcmp(base,"PRN")||!strcmp(base,"AUX")||!strcmp(base,"NUL"))return 0;
    if(b==4&&(!strncmp(base,"COM",3)||!strncmp(base,"LPT",3))&&base[3]>='0'&&base[3]<='9')return 0;
    return 1;
}
static int multi_line(const char **p,const char *prefix,char *out,size_t cap){
    size_t k=strlen(prefix),n,i;const char *s=*p,*e;
    if(strncmp(s,prefix,k))return 0;
    s+=k;e=strchr(s,'\n');if(!e)return 0;
    n=(size_t)(e-s);if(n>=cap)return 0;
    for(i=0;i<n;i++)if((unsigned char)s[i]<32||(unsigned char)s[i]>126)return 0;
    memcpy(out,s,n);out[n]=0;*p=e+1;return 1;
}
static int multi_parse(const char *src,Multi *m){
    char v[80],*sep;unsigned i,j,n=0;
    memset(m,0,sizeof *m);
    if(!multi_line(&src,"BRASSYN-BUNDLE-2",v,sizeof v)||*v||
       !multi_line(&src,"id=",m->id,sizeof m->id)||!multi_token(m->id,0)||
       !multi_line(&src,"version=",m->version,sizeof m->version)||!multi_token(m->version,1)||
       !multi_line(&src,"count=",v,sizeof v)||!v[0]||v[0]=='0'||strlen(v)>2)return 0;
    for(i=0;v[i];i++){if(v[i]<'0'||v[i]>'9')return 0;n=n*10+(unsigned)(v[i]-'0');}
    if(!n||n>MULTI_MAX)return 0;
    m->count=n;
    for(i=0;i<n;i++){
        if(!multi_line(&src,"file=",v,sizeof v)||(sep=strchr(v,'|'))==NULL)return 0;
        *sep++=0;
        if(!multi_name(v)||strlen(sep)!=64)return 0;
        for(j=0;j<64;j++)if(!strchr("0123456789abcdef",sep[j]))return 0;
        for(j=0;j<i;j++)if(!strcmp(m->files[j].name,v))return 0;
        strcpy(m->files[i].name,v);strcpy(m->files[i].sha,sep);
    }
    return *src==0;
}
static const MultiPin *multi_lookup(const char *id){
    unsigned i;for(i=0;i<MULTI_CATALOG_COUNT;i++)if(!strcmp(id,multi_catalog[i].id))return &multi_catalog[i];return NULL;
}
static int multi_hash(const char *f,const char *expected){
    char h[65];return regular(f)&&brassyn_sha256_file(f,h)&&!strcmp(h,expected);
}
static int multi_load(const char *f,const MultiPin *pin,Multi *m){
    char buf[2049];DWORD n=0;HANDLE h;BY_HANDLE_FILE_INFORMATION info;int ok;
    if(!local_path(f,0,1))return 0;
    h=CreateFileA(f,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,NULL);
    if(h==INVALID_HANDLE_VALUE)return 0;
    ok=GetFileInformationByHandle(h,&info)&&!(info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))&&
       !info.nFileSizeHigh&&info.nFileSizeLow>0&&info.nFileSizeLow<sizeof buf&&multi_hash(f,pin->pin)&&
       ReadFile(h,buf,sizeof buf,&n,NULL)&&n==info.nFileSizeLow;
    CloseHandle(h);
    if(!ok||memchr(buf,0,n))return 0;
    buf[n]=0;
    return multi_parse(buf,m)&&!strcmp(m->id,pin->id)&&!strcmp(m->version,pin->version);
}
static void multi_path(char d[CAP],const MultiPin *p,const char *suffix){sprintf(d,ROOT "\\%s%s",p->id,suffix);}
static int multi_state(const char *d,const MultiPin *pin,int partial,Multi *m){
    char f[MAX_PATH];WIN32_FIND_DATAA fd;HANDLE h;unsigned i,seen=0,mask=0;int ok=1;
    if(strlen(d)>MAX_PATH-16||!local_path(d,1,1))return 0;
    sprintf(f,"%s\\%s",d,MULTI_RECEIPT);if(!multi_load(f,pin,m))return 0;
    for(i=0;i<m->count;i++){
        sprintf(f,"%s\\%s",d,m->files[i].name);
        if(!absent(f)){if(!multi_hash(f,m->files[i].sha))return 0;mask|=1U<<i;}
        else if(!partial)return 0;
    }
    sprintf(f,"%s\\*",d);h=FindFirstFileA(f,&fd);
    if(h==INVALID_HANDLE_VALUE)return 0;
    do{
        if(!strcmp(fd.cFileName,".")||!strcmp(fd.cFileName,".."))continue;
        if(fd.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))ok=0;
        if(!strcmp(fd.cFileName,MULTI_RECEIPT)){seen|=1U<<MULTI_MAX;continue;}
        for(i=0;i<m->count;i++)if(!strcmp(fd.cFileName,m->files[i].name)){seen|=1U<<i;break;}
        if(i==m->count)ok=0;
    }while(FindNextFileA(h,&fd));
    if(GetLastError()!=ERROR_NO_MORE_FILES)ok=0;
    FindClose(h);return ok&&seen==(mask|(1U<<MULTI_MAX));
}
static int multi_free(const MultiPin *p){
    char d[CAP];multi_path(d,p,"");if(!absent(d))return 0;
    multi_path(d,p,".NEW");if(!absent(d))return 0;
    multi_path(d,p,".DEL");return absent(d);
}
static int multi_verify(const MultiPin *p){char d[CAP];Multi m;multi_path(d,p,"");return multi_state(d,p,0,&m);}
static int multi_stage(const MultiPin *p,const char *source){
    char d[CAP],dst[CAP],src[MAX_PATH];Multi m,check;unsigned i,made=0;
    if(!multi_free(p)||!multi_state(source,p,0,&m))return 0;
    multi_path(d,p,".NEW");if(!CreateDirectoryA(d,NULL))return 0;
    for(i=0;i<m.count;i++){
        sprintf(src,"%s\\%s",source,m.files[i].name);child(dst,d,m.files[i].name);
        if(!copy_new(src,dst))goto fail;
        made|=1U<<i;if(!multi_hash(dst,m.files[i].sha))goto fail;
    }
    sprintf(src,"%s\\%s",source,MULTI_RECEIPT);child(dst,d,MULTI_RECEIPT);
    if(!copy_new(src,dst))goto fail;
    made|=1U<<MULTI_MAX;
    if(multi_state(d,p,0,&check))return 1;
fail:
    for(i=0;i<m.count;i++)if(made&(1U<<i)){child(dst,d,m.files[i].name);DeleteFileA(dst);}
    if(made&(1U<<MULTI_MAX)){child(dst,d,MULTI_RECEIPT);DeleteFileA(dst);}
    RemoveDirectoryA(d);return 0;
}
static int multi_install(const MultiPin *p,const char *src){
    char d[CAP],n[CAP];multi_path(d,p,"");multi_path(n,p,".NEW");
    return multi_stage(p,src)&&MoveFileA(n,d);
}
static int multi_cleanup(const MultiPin *p,const char *t){
    Multi m;unsigned i;char f[CAP];
    if(!multi_state(t,p,1,&m))return 0;
    for(i=0;i<m.count;i++){child(f,t,m.files[i].name);if(!absent(f)&&!DeleteFileA(f))return 0;}
    child(f,t,MULTI_RECEIPT);return DeleteFileA(f)&&RemoveDirectoryA(t);
}
static int multi_remove(const MultiPin *p){
    char d[CAP],n[CAP],t[CAP];Multi m;multi_path(d,p,"");multi_path(n,p,".NEW");multi_path(t,p,".DEL");
    return absent(n)&&absent(t)&&multi_state(d,p,0,&m)&&MoveFileA(d,t)&&multi_cleanup(p,t);
}
static int multi_recover(const MultiPin *p){
    char d[CAP],n[CAP],t[CAP];Multi m;multi_path(d,p,"");multi_path(n,p,".NEW");multi_path(t,p,".DEL");
    if(!absent(d))return 0;
    if(absent(t)&&multi_state(n,p,0,&m))return MoveFileA(n,d)!=0;
    if(absent(n)&&multi_state(t,p,1,&m))return multi_cleanup(p,t);
    return 0;
}
static int multi_selftest(void){
    const MultiPin *a=&multi_catalog[0],*b=&multi_catalog[1];Multi m;char tmp[MAX_PATH],work[MAX_PATH],d[CAP],t[CAP],n[CAP],f[CAP];DWORD len;HANDLE h;int ok=0;unsigned i;char max[2049];OSVERSIONINFOA os;
    ZeroMemory(&os,sizeof os);os.dwOSVersionInfoSize=sizeof os;
    if(!GetVersionExA(&os)||os.dwMajorVersion!=5||os.dwMinorVersion!=0)return 0;
    if(!multi_parse(DEMO_MANIFEST,&m)||m.count!=3||!multi_parse(NOTES_MANIFEST,&m)||m.count!=1||
       multi_parse("BRASSYN-BUNDLE-2\nid=x\nversion=1\ncount=17\n",&m)||
       multi_parse("BRASSYN-BUNDLE-2\nid=x\nversion=1\ncount=2\nfile=A.TXT|" ABC "\nfile=A.TXT|" ABC "\n",&m)||
       multi_parse("BRASSYN-BUNDLE-2\nid=x\nversion=1\ncount=1\nfile=CON.TXT|" ABC "\n",&m)||
       multi_parse("BRASSYN-BUNDLE-2\nid=x\nversion=1\ncount=1\nfile=../A.TXT|" ABC "\n",&m)||
       multi_parse("BRASSYN-BUNDLE-2\nid=x\nversion=1\ncount=1\nfile=BUNDLE.MFT|" ABC "\n",&m))return 0;
    strcpy(max,"BRASSYN-BUNDLE-2\nid=x\nversion=1\ncount=16\n");
    for(i=0;i<16;i++)sprintf(max+strlen(max),"file=F%02u.TXT|" ABC "\n",i);
    if(!multi_parse(max,&m)||m.count!=16)return 0;
    len=GetTempPathA(sizeof tmp,tmp);
    if(!len||len>=sizeof tmp||!GetTempFileNameA(tmp,"bpm",0,work)||!DeleteFileA(work)||!CreateDirectoryA(work,NULL)||!SetCurrentDirectoryA(work))return 0;
    h=lock_root();if(h==INVALID_HANDLE_VALUE)return 0;
    if(!CreateDirectoryA("A",NULL)||!CreateDirectoryA("B",NULL)||
       !write_new("A\\BUNDLE.MFT",DEMO_MANIFEST)||!write_new("A\\FIRST.TXT","abc")||
       !write_new("A\\SECOND.TXT","")||!write_new("B\\BUNDLE.MFT",NOTES_MANIFEST)||!write_new("B\\README.TXT","hello"))goto done;
    if(multi_install(a,"A")||!multi_free(a)||!write_new("A\\THIRD.TXT","wrong")||
       multi_install(a,"A")||!multi_free(a)||!DeleteFileA("A\\THIRD.TXT")||!write_new("A\\THIRD.TXT","hello"))goto done;
    if(!DeleteFileA("A\\BUNDLE.MFT")||!write_new("A\\BUNDLE.MFT",NOTES_MANIFEST)||multi_install(a,"A")||!multi_free(a)||
       !DeleteFileA("A\\BUNDLE.MFT")||!write_new("A\\BUNDLE.MFT",DEMO_MANIFEST))goto done;
    if(!write_new("A\\EXTRA.TXT","keep")||multi_install(a,"A")||!DeleteFileA("A\\EXTRA.TXT")||
       multi_install(b,"A")||!multi_stage(a,"A")||multi_verify(a)||!multi_recover(a)||!multi_verify(a)||
       multi_install(a,"A")||!multi_install(b,"B")||!multi_verify(b))goto done;
    multi_path(d,a,"");multi_path(t,a,".DEL");multi_path(n,a,".NEW");child(f,d,"USER.TXT");
    if(!write_new(f,"keep")||multi_remove(a)||!regular(f)||!DeleteFileA(f))goto done;
    child(f,d,"THIRD.TXT");if(!DeleteFileA(f)||!write_new(f,"wrong")||multi_verify(a)||multi_remove(a)||!DeleteFileA(f)||!write_new(f,"hello"))goto done;
    if(!MoveFileA(d,t))goto done;
    child(f,t,"SECOND.TXT");if(!DeleteFileA(f))goto done;
    child(f,t,"USER.TXT");if(!write_new(f,"keep")||multi_recover(a)||!regular(f)||!DeleteFileA(f)||
       !multi_recover(a)||!multi_free(a)||!multi_verify(b)||!multi_remove(b)||!multi_free(b))goto done;
    if(!multi_install(a,"A")||!multi_verify(a)||!multi_remove(a)||!multi_free(a))goto done;
    if(!CreateDirectoryA(n,NULL))goto done;
    child(f,n,"UNKNOWN.TXT");if(!write_new(f,"keep")||multi_recover(a)||!regular(f)||!DeleteFileA(f)||!RemoveDirectoryA(n))goto done;
    ok=1;
done:
    CloseHandle(h);
    if(ok){DeleteFileA("A\\BUNDLE.MFT");DeleteFileA("A\\FIRST.TXT");DeleteFileA("A\\SECOND.TXT");DeleteFileA("A\\THIRD.TXT");RemoveDirectoryA("A");
        DeleteFileA("B\\BUNDLE.MFT");DeleteFileA("B\\README.TXT");RemoveDirectoryA("B");DeleteFileA(ROOT "\\LOCK.LCK");RemoveDirectoryA(ROOT);SetCurrentDirectoryA(tmp);RemoveDirectoryA(work);}
    return ok;
}
static void multi_report(int ok){
    const char *s=ok?"SP8_MULTI_NATIVE_PASS\r\n":"SP8_MULTI_NATIVE_FAIL\r\n";
    DWORD n;HANDLE h=CreateFileA("COM1",GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
    if(h!=INVALID_HANDLE_VALUE){DCB d;ZeroMemory(&d,sizeof d);d.DCBlength=sizeof d;
        if(GetCommState(h,&d)){d.BaudRate=CBR_9600;d.ByteSize=8;d.Parity=NOPARITY;d.StopBits=ONESTOPBIT;SetCommState(h,&d);}
        WriteFile(h,s,(DWORD)strlen(s),&n,NULL);CloseHandle(h);}
    fputs(s,stdout);
}
#ifndef BRASSYN_MULTI_NO_MAIN
int main(int argc,char **argv){
    const MultiPin *p=NULL;HANDLE h;unsigned i;int ok=0;
    if(argc==2&&!strcmp(argv[1],"--selftest")){ok=multi_selftest();multi_report(ok);return ok?0:1;}
    h=lock_root();if(h==INVALID_HANDLE_VALUE){puts("Unsafe working directory or package store locked");return 1;}
    if(argc==2&&!strcmp(argv[1],"list")){for(i=0;i<MULTI_CATALOG_COUNT;i++)printf("%s %s %s\n",multi_catalog[i].id,multi_catalog[i].version,multi_verify(&multi_catalog[i])?"installed":multi_free(&multi_catalog[i])?"available":"needs inspection");ok=1;}
    else if(argc>=3&&(p=multi_lookup(argv[2]))!=NULL){
        if(argc==3&&!strcmp(argv[1],"verify"))ok=multi_verify(p);
        else if(argc==5&&!strcmp(argv[1],"install")&&!strcmp(argv[4],"--confirm"))ok=multi_install(p,argv[3]);
        else if(argc==4&&!strcmp(argv[3],"--confirm")){
            if(!strcmp(argv[1],"remove"))ok=multi_remove(p);
            else if(!strcmp(argv[1],"recover"))ok=multi_recover(p);
        }
    }else puts("Usage: brmulti list | install ID SOURCE_DIR --confirm | verify ID | remove ID --confirm | recover ID --confirm");
    CloseHandle(h);puts(ok?"OK":"REFUSED OR FAILED");return ok?0:1;
}
#endif
