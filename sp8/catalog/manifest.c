/* SPDX-License-Identifier: MIT
 * SP8 experimental manifest validation + read-only payload verification.
 * Fixed-order ASCII v1 records; no installation or execution.
 */
#ifdef _WIN32
#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
#endif
#include <stdio.h>
#include <string.h>
#include <stddef.h>
int brassyn_sha256_file(const char *path,char out[65]);
typedef struct { char id[33], version[25], payload[65], sha[65]; } Package;
static int alnum_ascii(char c){return (c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9');}
static char lower_ascii(char c){return c>='A'&&c<='Z'?(char)(c+'a'-'A'):c;}
static int same_ascii(const char *a,const char *b){
    while(*a&&*b){if(lower_ascii(*a++)!=lower_ascii(*b++))return 0;}return *a==*b;
}
static int token(const char *s,int dots){
    size_t n=strlen(s),i;
    if(!n||!alnum_ascii(s[0])||!alnum_ascii(s[n-1]))return 0;
    for(i=0;i<n;i++)if(!alnum_ascii(s[i])&&s[i]!='-'&&s[i]!='_'&&!(dots&&s[i]=='.'))return 0;
    return !strstr(s,"..");
}
static int basename_ok(const char *s){
    char stem[65];size_t n=strcspn(s,".");
    if(!token(s,1)||n>=sizeof stem)return 0;
    memcpy(stem,s,n);stem[n]=0;
    if(same_ascii(stem,"con")||same_ascii(stem,"prn")||same_ascii(stem,"aux")||same_ascii(stem,"nul"))return 0;
    if(n==4&&(lower_ascii(stem[0])=='c'||lower_ascii(stem[0])=='l')&&stem[3]>='0'&&stem[3]<='9'){
        stem[3]=0;if(same_ascii(stem,"com")||same_ascii(stem,"lpt"))return 0;
    }
    return 1;
}
static int record(const char **p,const char *prefix,char *out,size_t cap){
    const char *s=*p,*e;size_t k=strlen(prefix),n;
    if(strncmp(s,prefix,k))return 0;
    s+=k;e=strchr(s,'\n');if(!e)return 0;
    n=(size_t)(e-s);if(n&&s[n-1]=='\r')n--;
    if(n>=cap)return 0;
    memcpy(out,s,n);out[n]=0;*p=e+1;return 1;
}
static int parse(const char *p,Package *pkg){
    char header[2];size_t i;
    if(!record(&p,"BRASSYN-PACKAGE-1",header,sizeof header)||*header||
       !record(&p,"id=",pkg->id,sizeof pkg->id)||
       !record(&p,"version=",pkg->version,sizeof pkg->version)||
       !record(&p,"payload=",pkg->payload,sizeof pkg->payload)||
       !record(&p,"sha256=",pkg->sha,sizeof pkg->sha)||*p)return 0;
    if(!token(pkg->id,0)||!token(pkg->version,1)||!basename_ok(pkg->payload)||strlen(pkg->sha)!=64)return 0;
    for(i=0;i<64;i++)if(!strchr("0123456789abcdef",pkg->sha[i]))return 0;
    return 1;
}
static int read_manifest(const char *path,Package *pkg){
    char buf[513];FILE *f=fopen(path,"rb");size_t n,i;int ok;
    if(!f)return 0;
    n=fread(buf,1,sizeof buf,f);ok=!ferror(f);if(fclose(f))ok=0;
    if(!ok||n==sizeof buf||!n)return 0;
    for(i=0;i<n;i++)if((unsigned char)buf[i]<32&&buf[i]!='\n'&&buf[i]!='\r')return 0;
    buf[n]=0;return parse(buf,pkg);
}
static const char *file_base(const char *p){
    const char *base=p;while(*p){if(*p=='/'||*p=='\\')base=p+1;p++;}return base;
}
#define HASH "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
#define HEAD "BRASSYN-PACKAGE-1\nid=fixture\nversion=1.0\n"
#define TAIL "\nsha256=" HASH "\n"
static int selftest(void){
    Package p;
    return parse(HEAD "payload=GOOD.TXT" TAIL,&p)&&
        !strcmp(p.id,"fixture")&&!strcmp(p.version,"1.0")&&!strcmp(p.payload,"GOOD.TXT")&&!strcmp(p.sha,HASH)&&
        parse("BRASSYN-PACKAGE-1\r\nid=fixture\r\nversion=1.0\r\npayload=GOOD.TXT\r\nsha256=" HASH "\r\n",&p)&&
        !parse(HEAD "payload=../GOOD.TXT" TAIL,&p)&&
        !parse(HEAD "payload=C:GOOD.TXT" TAIL,&p)&&
        !parse(HEAD "payload=CON.TXT" TAIL,&p)&&
        !parse(HEAD "payload=lpt1.txt" TAIL,&p)&&
        !parse(HEAD "payload=COM0" TAIL,&p)&&
        !parse(HEAD "payload=GOOD.TXT." TAIL,&p)&&
        !parse(HEAD "payload=GOOD.TXT " TAIL,&p)&&
        !parse(HEAD "id=duplicate\npayload=GOOD.TXT" TAIL,&p)&&
        !parse(HEAD "payload=GOOD.TXT" TAIL "extra=bad\n",&p)&&
        !parse(HEAD "payload=GOOD.TXT\nsha256=abc\n",&p);
}
static void report(int ok){
    const char *line=ok?"SP8_MANIFEST_SELFTEST_PASS\r\n":"SP8_MANIFEST_SELFTEST_FAIL\r\n";
#ifdef _WIN32
    HANDLE h=CreateFileA("COM1",GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
    if(h!=INVALID_HANDLE_VALUE){DCB d;DWORD n;ZeroMemory(&d,sizeof d);d.DCBlength=sizeof d;
        if(GetCommState(h,&d)){d.BaudRate=CBR_9600;d.ByteSize=8;d.Parity=NOPARITY;d.StopBits=ONESTOPBIT;SetCommState(h,&d);}
        WriteFile(h,line,(DWORD)strlen(line),&n,NULL);CloseHandle(h);}
#endif
    fputs(line,stdout);
}
int main(int argc,char **argv){
    Package pkg;char digest[65];int ok;
    if(argc==2&&!strcmp(argv[1],"--selftest")){ok=selftest();report(ok);return ok?0:1;}
    if((argc!=3||strcmp(argv[1],"check"))&&(argc!=4||strcmp(argv[1],"verify"))){
        fputs("Usage: manifest --selftest | check MANIFEST | verify MANIFEST PAYLOAD\n",stderr);return 2;
    }
    if(!read_manifest(argv[2],&pkg)){fputs("Invalid manifest\n",stderr);return 2;}
    if(argc==3){printf("%s %s %s %s\n",pkg.id,pkg.version,pkg.payload,pkg.sha);return 0;}
    if(!same_ascii(file_base(argv[3]),pkg.payload)||!brassyn_sha256_file(argv[3],digest)){
        fputs("Payload name mismatch or read error\n",stderr);return 2;
    }
    ok=!strcmp(digest,pkg.sha);puts(ok?"MANIFEST PAYLOAD MATCH":"MANIFEST PAYLOAD MISMATCH");return ok?0:1;
}
