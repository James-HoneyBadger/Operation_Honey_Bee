/* SPDX-License-Identifier: MIT */
/* Lab-only: import the exact ephemeral Brassyn test CA in a disposable VM.
 * Do not run on the host or a production Windows installation. */
#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include <string.h>
#include "manifest.h"
#ifndef BRASSYN_LAB_CA_SHA256
#error Define the SHA-256 of an independently verified locally generated lab CA
#endif
#ifndef BRASSYN_LAB_CA_LENGTH
#error Define the exact DER file length of the same lab CA
#endif
#define PIN BRASSYN_LAB_CA_SHA256
int main(int argc,char **argv){
  char hash[65];BYTE data[4096];DWORD n=0,err=0;HANDLE f;HCERTSTORE s;PCCERT_CONTEXT cert=NULL;BOOL ok;OSVERSIONINFOA v;
  ZeroMemory(&v,sizeof v);v.dwOSVersionInfoSize=sizeof v;
  if(argc!=3||strcmp(argv[2],"--disposable-lab-confirm")||!GetVersionExA(&v)||v.dwMajorVersion!=5||v.dwMinorVersion!=0)return 2;
  if(!brassyn_sha256_file(argv[1],hash)||strcmp(hash,PIN)){puts("CA hash mismatch");return 3;}
  f=CreateFileA(argv[1],GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
  if(f==INVALID_HANDLE_VALUE)return 4;
  ok=ReadFile(f,data,sizeof data,&n,NULL);CloseHandle(f);
  if(!ok||n!=BRASSYN_LAB_CA_LENGTH)return 5;
  s=CertOpenSystemStoreA(0,"ROOT");
  if(!s){printf("ROOT open failed %lu\n",(unsigned long)GetLastError());return 6;}
  ok=CertAddEncodedCertificateToStore(s,X509_ASN_ENCODING,data,n,CERT_STORE_ADD_NEW,&cert);
  if(!ok)err=GetLastError();
  if(cert)CertFreeCertificateContext(cert);
  CertCloseStore(s,0);
  if(!ok){printf("CA import failed %lu\n",(unsigned long)err);return 7;}
  puts("SP8_TLS_LAB_CA_IMPORTED");return 0;
}
