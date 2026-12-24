/* Original PE32 resource-accelerator witness, no menus or host launches. */
#include "win32.h"
#define WM_COMMAND 0x111u
#define WM_CHAR 0x102u
#define WM_SYSKEYDOWN 0x104u
#define WM_SYSCHAR 0x106u
extern HANDLE WINAPI LoadAcceleratorsA(HINSTANCE,const char*);
extern int WINAPI TranslateAcceleratorA(HWND,HANDLE,const MSG*);
static unsigned phase,commands,c_down,c_chars;
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_PAINT) {
        PAINTSTRUCT ps;
        HDC d=BeginPaint(w,&ps);
        COLORREF color=phase==0?RGB(255,87,87):phase==1?RGB(87,255,255):
                       phase==2?RGB(255,87,255):phase==3?RGB(255,255,87):phase==4?RGB(87,255,87):RGB(87,87,255);
        HBRUSH b=CreateSolidBrush(color);
        HGDIOBJ old;
        if(!d||!b)ExitProcess(50);
        old=SelectObject(d,b);
        if(!old||!PatBlt(d,35,28,70,60,PATCOPY)||SelectObject(d,old)!=b||
           !DeleteObject(b)||!EndPaint(w,&ps))ExitProcess(51);
        return 0;
    }
    if(m==WM_COMMAND) {
        if(HIWORD(wp)!=1||lp)ExitProcess(52);
        if(phase==0&&LOWORD(wp)==101)phase=1;
        else if(phase==1&&LOWORD(wp)==102)phase=2;
        else if(phase==3&&LOWORD(wp)==104)phase=4;
        else if(phase==4&&LOWORD(wp)==105)phase=5;
        else ExitProcess(53);
        ++commands;InvalidateRect(w,NULL,FALSE);return 0;
    }
    if(m==WM_KEYDOWN) {
        if(wp==27) {
            if(phase!=5||commands!=4||c_down!=1||c_chars!=1)ExitProcess(54);
            DestroyWindow(w);return 0;
        }
        if(wp!='C'||phase!=2||c_down)ExitProcess(55);
        ++c_down;return 0;
    }
    if(m==WM_SYSKEYDOWN||m==WM_SYSCHAR)ExitProcess(62); /* Alt accelerator is consumed */
    if(m==WM_CHAR) {
        if(wp!='c'||phase!=2||c_down!=1||c_chars)ExitProcess(56);
        ++c_chars;phase=3;InvalidateRect(w,NULL,FALSE);return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"AccelWitness"};
void entry(void)
{
    HWND w;MSG m;HANDLE first,second;
    cls.hInstance=GetModuleHandleA(NULL);
    first=LoadAcceleratorsA(cls.hInstance,(const char*)1);
    if(!first||LoadAcceleratorsA(cls.hInstance,(const char*)3))ExitProcess(57);
    second=LoadAcceleratorsA(cls.hInstance,(const char*)2);
    if(!first||!second||first==second||
       LoadAcceleratorsA(cls.hInstance,(const char*)1)!=first||
       LoadAcceleratorsA(cls.hInstance,(const char*)3))ExitProcess(57);
    if(!RegisterClass(&cls))ExitProcess(58);
    w=CreateWindow("AccelWitness","Resource accelerator",WS_CAPTION|WS_SYSMENU,
                   88,74,240,160,NULL,NULL,cls.hInstance,NULL);
    if(!w)ExitProcess(59);
    ShowWindow(w,5);
    if(!UpdateWindow(w))ExitProcess(60);
    while(GetMessage(&m,NULL,0,0)>0) {
        unsigned before=commands;
        if(TranslateAcceleratorA(w,phase==3?second:first,&m)) {
            if(commands!=before+1)ExitProcess(61);
        } else {
            TranslateMessage(&m);
            DispatchMessage(&m);
        }
    }
    ExitProcess((UINT)m.wParam);
}
