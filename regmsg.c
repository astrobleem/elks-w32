/* Original Win32 witness: bounded private named messages and owned dispatch. */
#include "win32.h"
#define PM_REMOVE 1u
extern UINT WINAPI RegisterWindowMessageA(const char *);
extern BOOL WINAPI PostMessageA(HWND,UINT,WPARAM,LPARAM);
extern BOOL WINAPI PeekMessageA(MSG*,HWND,UINT,UINT,UINT);
extern DWORD WINAPI GetLastError(void);
static HWND owner;
static UINT first,second;
static unsigned phase,received;
static char name[257];
static void need(int condition,UINT code){if(!condition)ExitProcess(code);}
static void __attribute__((noinline)) put(volatile char *dst,char ch){*dst=ch;}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        owner=w;
        need(!PostMessageA(w,0xc008u,0,0)&&GetLastError()==87,21);
        need(!PostMessageA((HWND)0xffffu,first,0,0)&&GetLastError()==1400,22);
        need(!PostMessageA((HWND)2,second,0,0)&&GetLastError()==1400,23);
        need(PostMessageA(w,first,0x12345678u,(LPARAM)0xfedcba98u),24);
        need(PostMessageA(w,second,0xabcdef01u,(LPARAM)0x87654321u)&&!received,25);return 0;
    }
    if(m==first){
        need((DWORD)wp==0x12345678u&&(DWORD)lp==0xfedcba98u&&!phase&&!received,26);
        ++received;return 0x10203040u;
    }
    if(m==second){
        if(received==1){
            need(!phase&&(DWORD)wp==0xabcdef01u&&(DWORD)lp==0x87654321u,27);
            ++received;phase=1;InvalidateRect(w,NULL,FALSE);return 0x50607080u;
        }
        need(received==2&&phase==1&&wp==44&&lp==55,28);
        ++received;phase=2;InvalidateRect(w,NULL,FALSE);return 0;
    }
    if(m==WM_KEYDOWN){
        if(wp=='A'){need(phase==1&&PostMessageA(w,second,44,55),29);return 0;}
        if(wp==27){need(phase==2&&received==3,30);DestroyWindow(w);return 0;}
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(!phase?RGB(255,87,87):phase==1?RGB(87,255,255):RGB(255,87,255));
        HGDIOBJ old;
        need(d&&b,31);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,80,12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),32);
        return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"Registered"};
void entry(void)
{
    MSG m;HWND w;unsigned i;
    need(!RegisterWindowMessageA(NULL)&&GetLastError()==87,33);
    need(!RegisterWindowMessageA((const char*)1)&&GetLastError()==87,34);
    need(!RegisterWindowMessageA("")&&!RegisterWindowMessageA("#13")&&!RegisterWindowMessageA("bad\nname"),35);
    for(i=0;i<256;++i)put(name+i,'X');
    need(!RegisterWindowMessageA(name)&&GetLastError()==87,36);
    put(name+255,0);first=RegisterWindowMessageA(name);need(first==0xc000u,37);
    for(i=0;i<255;++i)put(name+i,'x');
    need(RegisterWindowMessageA(name)==first,38);
    put(name,0);
    second=RegisterWindowMessageA("W32.Demo.Message");need(second==0xc001u,39);
    need(RegisterWindowMessageA("w32.demo.message")==second,40);
    for(i=2;i<8;++i){
        put(name,(char)('0'+i));put(name+1,0);need(RegisterWindowMessageA(name)==0xc000u+i,41);
    }
    need(!RegisterWindowMessageA("Too many")&&GetLastError()==8,42);
    need(RegisterWindowMessageA("W32.Demo.Message")==second&&GetLastError()==8,43);
    for(i=0;i<255;++i)put(name+i,'X');put(name+255,0);
    need(RegisterWindowMessageA(name)==first,44);
    cls.hInstance=GetModuleHandleA(NULL);need(RegisterClass(&cls)!=0,45);
    w=CreateWindow("Registered","Owned registered messages",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,cls.hInstance,NULL);
    need(w&&w==owner&&!received,46);ShowWindow(w,5);need(UpdateWindow(w),47);
    need(PeekMessageA(&m,NULL,0,0,PM_REMOVE)&&m.message==first&&m.hwnd==w&&m.wParam==0x12345678u&&(DWORD)m.lParam==0xfedcba98u,48);
    need(!TranslateMessage(&m)&&!received&&DispatchMessage(&m)==0x10203040u&&received==1,49);
    need(GetMessage(&m,NULL,0,0)&&m.message==second&&m.hwnd==w&&m.wParam==0xabcdef01u&&(DWORD)m.lParam==0x87654321u,50);
    need(!TranslateMessage(&m)&&DispatchMessage(&m)==0x50607080u&&phase==1&&received==2,51);
    while(GetMessage(&m,NULL,0,0)>0){TranslateMessage(&m);DispatchMessage(&m);}
    need(phase==2&&received==3&&RegisterWindowMessageA("W32.Demo.Message")==second,52);
    need(!PostMessageA(w,second,0,0)&&GetLastError()==1400,53);
    ExitProcess((UINT)m.wParam);
}
