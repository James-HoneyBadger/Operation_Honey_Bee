/* Brassyn SP8 - original read-only catalog prototype; research only. */
#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>

static HWND catalog;
static const char *rows[][3] = {
    {"Python", "2.7.3", "SP7 evidence"},
    {"Perl", "5.12.3.0", "SP7 evidence"},
    {"Lua", "5.5.1", "SP7 evidence"},
    {"GNU tools", "SP7", "SP7 evidence"},
    {"PHXJS", "SP7", "SP7 evidence"},
    {"Chromium", "150.0.7871.256", "Not run"},
    {"Chromium", "160.0.8166.0", "Not run"},
    {"Supermium", "144 R5 RC1", "Not run"}
};
static int add_rows(HWND hwnd) {
    const char *headers[] = {"Package", "Version", "Qualification"};
    int widths[] = {150, 170, 190};
    int i, j;
    for (i=0; i<3; ++i) {
        LVCOLUMNA col;
        ZeroMemory(&col,sizeof col);
        col.mask=LVCF_TEXT|LVCF_WIDTH;
        col.pszText=(LPSTR)headers[i]; col.cx=widths[i];
        if (SendMessageA(hwnd,LVM_INSERTCOLUMNA,i,(LPARAM)&col)<0) return 0;
    }
    for (i=0; i<(int)(sizeof rows/sizeof rows[0]); ++i) {
        LVITEMA item;
        ZeroMemory(&item,sizeof item);
        item.mask=LVIF_TEXT; item.iItem=i; item.pszText=(LPSTR)rows[i][0];
        if (SendMessageA(hwnd,LVM_INSERTITEMA,0,(LPARAM)&item)<0) return 0;
        for (j=1;j<3;++j) {
            item.iSubItem=j; item.pszText=(LPSTR)rows[i][j];
            if (!SendMessageA(hwnd,LVM_SETITEMTEXTA,i,(LPARAM)&item)) return 0;
        }
    }
    return 1;
}
static LRESULT CALLBACK wndproc(HWND hwnd,UINT msg,WPARAM w,LPARAM l) {
    switch(msg) {
    case WM_CREATE:
        catalog=CreateWindowExA(WS_EX_CLIENTEDGE,WC_LISTVIEWA,"",
            WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SINGLESEL,
            0,0,100,100,hwnd,(HMENU)1,GetModuleHandleA(NULL),NULL);
        if (!catalog || !add_rows(catalog)) return -1;
        SendMessageA(catalog,WM_SETFONT,(WPARAM)GetStockObject(DEFAULT_GUI_FONT),TRUE);
        SendMessageA(catalog,LVM_SETEXTENDEDLISTVIEWSTYLE,0,LVS_EX_FULLROWSELECT);
        return 0;
    case WM_SIZE:
        if(catalog) MoveWindow(catalog,8,8,LOWORD(l)>16?LOWORD(l)-16:0,
            HIWORD(l)>16?HIWORD(l)-16:0,TRUE);
        return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    default: return DefWindowProcA(hwnd,msg,w,l);
    }
}
static int report(int ok) {
    const char *line=ok?"SP8_CATALOG_NATIVE_PASS\r\n":"SP8_CATALOG_NATIVE_FAIL\r\n";
    HANDLE port=CreateFileA("COM1",GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
    DWORD n=0;
    if(port!=INVALID_HANDLE_VALUE) {
        DCB dcb;
        ZeroMemory(&dcb,sizeof dcb); dcb.DCBlength=sizeof dcb;
        if(GetCommState(port,&dcb)){dcb.BaudRate=CBR_9600; dcb.ByteSize=8;
            dcb.Parity=NOPARITY; dcb.StopBits=ONESTOPBIT; SetCommState(port,&dcb);}
        WriteFile(port,line,(DWORD)strlen(line),&n,NULL); CloseHandle(port);
    }
    return ok ? 0 : 1;
}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR cmd,int show) {
    WNDCLASSA wc; HWND hwnd; MSG msg; OSVERSIONINFOA os;
    int selftest=strcmp(cmd,"--selftest")==0;
    (void)prev;
    InitCommonControls();
    ZeroMemory(&wc,sizeof wc); wc.lpfnWndProc=wndproc; wc.hInstance=inst;
    wc.lpszClassName="BrassynCatalog"; wc.hCursor=LoadCursorA(NULL,IDC_ARROW);
    wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);
    if(!RegisterClassA(&wc)) return selftest?report(0):1;
    hwnd=CreateWindowA(wc.lpszClassName,"Brassyn Package Catalog - SP8 research",
        WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,570,340,NULL,NULL,inst,NULL);
    if(!hwnd) return selftest?report(0):1;
    if(selftest) {
        int ok; ZeroMemory(&os,sizeof os); os.dwOSVersionInfoSize=sizeof os;
        ok=GetVersionExA(&os) && os.dwMajorVersion==5 && os.dwMinorVersion==0 &&
            SendMessageA(catalog,LVM_GETITEMCOUNT,0,0)==8;
        DestroyWindow(hwnd); return report(ok);
    }
    ShowWindow(hwnd,show); UpdateWindow(hwnd);
    while(GetMessageA(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessageA(&msg);}
    return 0;
}
