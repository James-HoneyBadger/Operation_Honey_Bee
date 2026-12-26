/* SPDX-License-Identifier: MIT — original Windows 2000 native package UI. */
#define BRASSYN_BUNDLE_NO_MAIN
#include "brbundle.c"
#define BRASSYN_MULTI_EMBEDDED
#define BRASSYN_MULTI_NO_MAIN
#include "brmulti.c"
#define GUI_COUNT (3+MULTI_CATALOG_COUNT)
#include <commdlg.h>
static HWND list, status, buttons[4];
static int testing;
static void font(HWND h){SendMessageA(h,WM_SETFONT,(WPARAM)GetStockObject(DEFAULT_GUI_FONT),TRUE);}
static void refresh(void){
    HANDLE h=lock_root();unsigned i;char row[128];int sel=(int)SendMessageA(list,LB_GETCURSEL,0,0);
    SendMessageA(list,LB_RESETCONTENT,0,0);
    for(i=0;i<2;i++){
        const char *s=h==INVALID_HANDLE_VALUE?"store unavailable":verify(&approved[i])?"Installed":any(&approved[i])?"Needs inspection":"Available";
        sprintf(row,"%s   %s   %s",approved[i].id,approved[i].version,s);
        SendMessageA(list,LB_ADDSTRING,0,(LPARAM)row);
    }
    sprintf(row,"bundle   1.0   %s",h==INVALID_HANDLE_VALUE?"store unavailable":bundle_state(DEST,0)?"Installed":free_bundle()?"Available":"Needs inspection");
    SendMessageA(list,LB_ADDSTRING,0,(LPARAM)row);
    for(i=0;i<MULTI_CATALOG_COUNT;i++){
        const MultiPin *mp=&multi_catalog[i];
        const char *s=h==INVALID_HANDLE_VALUE?"store unavailable":multi_verify(mp)?"Installed":multi_free(mp)?"Available":"Needs inspection";
        sprintf(row,"%s   %s   %s",mp->id,mp->version,s);SendMessageA(list,LB_ADDSTRING,0,(LPARAM)row);
    }
    if(h!=INVALID_HANDLE_VALUE)CloseHandle(h);
    SendMessageA(list,LB_SETCURSEL,sel>=0&&(unsigned)sel<GUI_COUNT?sel:0,0);
}
static int choose(HWND owner,char out[MAX_PATH],const char *title,const char *filter){
    OPENFILENAMEA o;ZeroMemory(&o,sizeof o);out[0]=0;
    o.lStructSize=sizeof o;o.hwndOwner=owner;o.lpstrFile=out;o.nMaxFile=MAX_PATH;
    o.lpstrTitle=title;o.lpstrFilter=filter;o.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR|OFN_HIDEREADONLY;
    return GetOpenFileNameA(&o)!=0;
}
static void operation(HWND hwnd,int id){
    int i=(int)SendMessageA(list,LB_GETCURSEL,0,0),ok=0;
    const Package *p=NULL;const MultiPin *mp=NULL;Multi parsed;HANDLE h;DWORD n;char m[MAX_PATH],f[MAX_PATH],msg[128],*tail=NULL;Package selected;
    if(i<0||(unsigned)i>=GUI_COUNT||id<10||id>13)return;
    if(i<2)p=&approved[i];else if(i>=3)mp=&multi_catalog[i-3];
    if(id==10&&mp){
        if(!choose(hwnd,m,"Select BUNDLE.MFT in the approved package directory","Bundle manifest (BUNDLE.MFT)\0BUNDLE.MFT\0\0"))return;
        if(!local_path(m,0,1)||(n=GetFullPathNameA(m,sizeof f,f,&tail))==0||n>=sizeof f||!tail||lstrcmpiA(tail,MULTI_RECEIPT)||tail<=f+3){
            MessageBoxA(hwnd,"Select BUNDLE.MFT in a local package directory.","Brassyn",MB_OK|MB_ICONWARNING);return;
        }
        tail[-1]=0;
        if(!multi_state(f,mp,0,&parsed)){
            MessageBoxA(hwnd,"Package is not the selected catalog entry, or files are missing, changed or unexpected.","Brassyn",MB_OK|MB_ICONWARNING);return;
        }
    }else if(id==10&&i==2){
        if(!choose(hwnd,m,"Select PARTA.MFT in the approved two-file bundle","Bundle manifest (PARTA.MFT)\0PARTA.MFT\0\0"))return;
        if(!local_path(m,0,1)||(n=GetFullPathNameA(m,sizeof f,f,&tail))==0||n>=sizeof f||!tail||lstrcmpiA(tail,"PARTA.MFT")||
           tail<=f+3){
            MessageBoxA(hwnd,"Select PARTA.MFT in a local bundle directory.","Brassyn",MB_OK|MB_ICONWARNING);return;
        }
        tail[-1]=0;
        if(!local_path(f,1,1)||!bundle_state(f,0)){
            MessageBoxA(hwnd,"The two-file bundle is missing, changed, or contains unexpected files.","Brassyn",MB_OK|MB_ICONWARNING);return;
        }
    }else if(id==10){
        if(!choose(hwnd,m,"Select pinned package manifest","Manifest (*.mft)\0*.mft\0All files\0*.*\0\0")||
           !choose(hwnd,f,"Select original package payload","All files\0*.*\0\0"))return;
        if(!local_path(m,0,1)||!brassyn_read_manifest(m,&selected)||!same(&selected,p)){
            MessageBoxA(hwnd,"Manifest does not match the selected approved package.","Brassyn",MB_OK|MB_ICONWARNING);return;
        }
    }
    if(id!=11){
        sprintf(msg,"%s %s %s in the displayed private workspace?",id==10?"Install":id==12?"Remove":"Recover",mp?mp->id:p?p->id:"bundle",mp?mp->version:p?p->version:"1.0");
        if(MessageBoxA(hwnd,msg,"Confirm package operation",MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)!=IDYES)return;
    }
    h=lock_root();
    if(h!=INVALID_HANDLE_VALUE){
        if(mp){
            if(id==10)ok=multi_install(mp,f);
            else if(id==11)ok=multi_verify(mp);
            else if(id==12)ok=multi_remove(mp);
            else if(id==13)ok=multi_recover(mp);
        }else if(i==2){
            if(id==10)ok=bundle_install(f);
            else if(id==11)ok=bundle_state(DEST,0);
            else if(id==12)ok=bundle_remove();
            else if(id==13)ok=bundle_recover();
        }else if(id==10)ok=install_manifest(m,f);
        else if(id==11)ok=verify(p);
        else if(id==12)ok=remove_pkg(p);
        else if(id==13)ok=recover(p);
        CloseHandle(h);
    }
    SetWindowTextA(status,ok?(id==10?"Install completed.":id==11?"Integrity verified.":id==12?"Removal completed.":"Recovery completed."):"Refused or failed. Check package state and prerequisites.");
    refresh();
    SetFocus(buttons[id-10]);
}
static LRESULT CALLBACK proc(HWND hwnd,UINT msg,WPARAM w,LPARAM l){
    (void)l;
    switch(msg){
    case WM_CREATE:{
        char cwd[MAX_PATH];HWND label;unsigned i;const char *names[]={"&Install...","&Verify","Re&move...","&Recover..."};
        GetCurrentDirectoryA(sizeof cwd,cwd);
        label=CreateWindowA("STATIC","Private package workspace:",WS_CHILD|WS_VISIBLE,12,10,470,15,hwnd,NULL,NULL,NULL);font(label);
        label=CreateWindowA("STATIC",cwd,WS_CHILD|WS_VISIBLE|SS_LEFTNOWORDWRAP,12,28,490,18,hwnd,NULL,NULL,NULL);font(label);
        list=CreateWindowExA(WS_EX_CLIENTEDGE,"LISTBOX","",WS_CHILD|WS_VISIBLE|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT|WS_TABSTOP,12,54,490,94,hwnd,(HMENU)1,NULL,NULL);font(list);
        for(i=0;i<4;i++){buttons[i]=CreateWindowA("BUTTON",names[i],WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_PUSHBUTTON,12+122*i,158,112,28,hwnd,(HMENU)(INT_PTR)(10+i),NULL,NULL);font(buttons[i]);}
        status=CreateWindowA("STATIC","Offline research catalog: pinned manifests and local payloads only.",WS_CHILD|WS_VISIBLE,12,198,490,30,hwnd,NULL,NULL,NULL);font(status);
        if(!list||!status||!buttons[0]||!buttons[1]||!buttons[2]||!buttons[3])return -1;
        if(testing){SendMessageA(list,LB_ADDSTRING,0,(LPARAM)"fixture");SendMessageA(list,LB_ADDSTRING,0,(LPARAM)"empty");SendMessageA(list,LB_ADDSTRING,0,(LPARAM)"bundle");for(i=0;i<MULTI_CATALOG_COUNT;i++)SendMessageA(list,LB_ADDSTRING,0,(LPARAM)multi_catalog[i].id);}
        else refresh();
        return 0;}
    case WM_COMMAND:if(LOWORD(w)>=10&&LOWORD(w)<=13&&HIWORD(w)==BN_CLICKED)operation(hwnd,LOWORD(w));return 0;
    case WM_DESTROY:PostQuitMessage(0);return 0;
    default:return DefWindowProcA(hwnd,msg,w,l);
    }
}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR cmd,int show){
    WNDCLASSA wc;HWND hwnd;MSG msg;int ok;
    (void)prev;testing=!strcmp(cmd,"--selftest");
    ZeroMemory(&wc,sizeof wc);wc.lpfnWndProc=proc;wc.hInstance=inst;wc.lpszClassName="BrassynPackageManager";
    wc.hCursor=LoadCursorA(NULL,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);
    if(!RegisterClassA(&wc))return 1;
    hwnd=CreateWindowA(wc.lpszClassName,"Brassyn Package Manager - SP8 research",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,
        CW_USEDEFAULT,CW_USEDEFAULT,530,278,NULL,NULL,inst,NULL);
    if(!hwnd)return 1;
    if(testing){ok=SendMessageA(list,LB_GETCOUNT,0,0)==GUI_COUNT&&selftest();serial(ok);ok=ok&&bundle_selftest();bundle_report(ok);ok=ok&&multi_selftest();multi_report(ok);DestroyWindow(hwnd);return ok?0:1;}
    ShowWindow(hwnd,show);UpdateWindow(hwnd);
    while(GetMessageA(&msg,NULL,0,0)>0){if(!IsDialogMessageA(hwnd,&msg)){TranslateMessage(&msg);DispatchMessageA(&msg);}}
    return 0;
}
