/* SPDX-License-Identifier: MIT
 * Brassyn SP8 research: portable SHA-256 verifier, not a package installer.
 * Algorithm specified in FIPS 180-4. No OS crypto provider is required.
 */
#ifdef _WIN32
#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef struct { uint32_t h[8]; uint64_t bytes; unsigned used; unsigned char buf[64]; } SHA;
static const uint32_t K[64]={
0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
static uint32_t ror(uint32_t a,unsigned n){return (a>>n)|(a<<(32-n));}
static void block(SHA *s,const unsigned char *p){
    uint32_t w[64],a,b,c,d,e,f,g,h,t,u;unsigned i;
    for(i=0;i<16;i++)w[i]=((uint32_t)p[4*i]<<24)|((uint32_t)p[4*i+1]<<16)|((uint32_t)p[4*i+2]<<8)|p[4*i+3];
    for(i=16;i<64;i++){
        uint32_t x=w[i-15],y=w[i-2];
        w[i]=w[i-16]+(ror(x,7)^ror(x,18)^(x>>3))+w[i-7]+(ror(y,17)^ror(y,19)^(y>>10));
    }
    a=s->h[0];b=s->h[1];c=s->h[2];d=s->h[3];e=s->h[4];f=s->h[5];g=s->h[6];h=s->h[7];
    for(i=0;i<64;i++){
        t=h+(ror(e,6)^ror(e,11)^ror(e,25))+((e&f)^((~e)&g))+K[i]+w[i];
        u=(ror(a,2)^ror(a,13)^ror(a,22))+((a&b)^(a&c)^(b&c));
        h=g;g=f;f=e;e=d+t;d=c;c=b;b=a;a=t+u;
    }
    s->h[0]+=a;s->h[1]+=b;s->h[2]+=c;s->h[3]+=d;s->h[4]+=e;s->h[5]+=f;s->h[6]+=g;s->h[7]+=h;
}
static void init(SHA *s){
    static const uint32_t iv[]={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    memcpy(s->h,iv,sizeof iv);s->bytes=0;s->used=0;
}
static void update(SHA *s,const void *input,size_t n){
    const unsigned char *p=input;
    s->bytes+=(uint64_t)n;
    while(n){
        size_t k=64-s->used;if(k>n)k=n;
        memcpy(s->buf+s->used,p,k);s->used+=(unsigned)k;p+=k;n-=k;
        if(s->used==64){block(s,s->buf);s->used=0;}
    }
}
static void final(SHA *s,char out[65]){
    static const char hex[]="0123456789abcdef";unsigned i;uint64_t bits=s->bytes*8;
    s->buf[s->used++]=0x80;
    if(s->used>56){memset(s->buf+s->used,0,64-s->used);block(s,s->buf);s->used=0;}
    memset(s->buf+s->used,0,56-s->used);
    for(i=0;i<8;i++)s->buf[63-i]=(unsigned char)(bits>>(i*8));
    block(s,s->buf);
    for(i=0;i<64;i++)out[i]=hex[(s->h[i/8]>>(28-4*(i%8)))&15];
    out[64]=0;
}
int brassyn_sha256_file(const char *path,char out[65]){
    SHA s;unsigned char buf[4096];size_t n;FILE *f=fopen(path,"rb");int ok;
    if(!f)return 0;
    init(&s);while((n=fread(buf,1,sizeof buf,f))!=0)update(&s,buf,n);
    ok=!ferror(f);if(fclose(f))ok=0;
    if(ok)final(&s,out);
    return ok;
}
#ifndef BRASSYN_DIGEST_LIBRARY
static int valid(const char *s){
    size_t i;if(strlen(s)!=64)return 0;
    for(i=0;i<64;i++)if(!strchr("0123456789abcdef",s[i]))return 0;
    return 1;
}
static int vector(const char *data,const char *expect){
    SHA s;char out[65];init(&s);update(&s,data,strlen(data));final(&s,out);return !strcmp(out,expect);
}
static int selftest(void){
    SHA s;char out[65],a[1000];unsigned i;
    if(!vector("","e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855") ||
       !vector("abc","ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") ||
       !vector("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq","248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"))return 0;
    memset(a,'a',sizeof a);init(&s);for(i=0;i<1000;i++)update(&s,a,sizeof a);
    final(&s,out);return !strcmp(out,"cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0")&&valid(out)&&!valid("bad");
}
static void report(int ok){
    const char *line=ok?"SP8_DIGEST_SELFTEST_PASS\r\n":"SP8_DIGEST_SELFTEST_FAIL\r\n";
#ifdef _WIN32
    HANDLE h=CreateFileA("COM1",GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
    if(h!=INVALID_HANDLE_VALUE){DCB d;DWORD n;ZeroMemory(&d,sizeof d);d.DCBlength=sizeof d;
        if(GetCommState(h,&d)){d.BaudRate=CBR_9600;d.ByteSize=8;d.Parity=NOPARITY;d.StopBits=ONESTOPBIT;SetCommState(h,&d);}
        WriteFile(h,line,(DWORD)strlen(line),&n,NULL);CloseHandle(h);}
#endif
    fputs(line,stdout);
}
int main(int argc,char **argv){
    char out[65];int ok;
    if(argc==2&&!strcmp(argv[1],"--selftest")){ok=selftest();report(ok);return ok?0:1;}
    if(argc==3&&!strcmp(argv[1],"hash")){
        if(!brassyn_sha256_file(argv[2],out)){fputs("Read error\n",stderr);return 1;}
        puts(out);return 0;
    }
    if(argc==4&&!strcmp(argv[1],"verify")){
        if(!valid(argv[2])||!brassyn_sha256_file(argv[3],out)){fputs("Invalid hash or read error\n",stderr);return 2;}
        ok=!strcmp(out,argv[2]);puts(ok?"SHA256 MATCH":"SHA256 MISMATCH");return ok?0:1;
    }
    fputs("Usage: digest --selftest | hash FILE | verify LOWERCASE_SHA256 FILE\n",stderr);return 2;
}
#endif
