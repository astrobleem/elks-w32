/* Original PE32 held-key observation. Green means received PRESS,
 * cyan means received RELEASE. No timer or guessed release state. */
#include "win32.h"
static unsigned down_count,up_count,phase;
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_PAINT) {
        PAINTSTRUCT ps;
        HDC d=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(phase==0?RGB(255,87,87):phase==1?RGB(87,255,87):RGB(87,255,255));
        HGDIOBJ old;
        if(!d||!b)ExitProcess(40);
        old=SelectObject(d,b);
        if(!old||!PatBlt(d,35,28,70,60,PATCOPY)||
           SelectObject(d,old)!=b||!DeleteObject(b)||!EndPaint(w,&ps))ExitProcess(41);
        return 0;
    }
    if(m==WM_KEYDOWN) {
        if(wp==27) {
            if(!down_count)ExitProcess(42);
            DestroyWindow(w);return 0;
        }
        if(wp=='A') {
            if((DWORD)lp!=1u)ExitProcess(43);
            ++down_count;phase=1;InvalidateRect(w,NULL,FALSE);
        }
        return 0;
    }
    if(m==WM_KEYUP) {
        if(wp!='A'||!down_count||(DWORD)lp!=0xc0000001u)ExitProcess(44);
        ++up_count;phase=2;InvalidateRect(w,NULL,FALSE);
        return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(up_count?76:0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"KeyHold"};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=GetModuleHandleA(NULL);
    if(!RegisterClass(&cls))ExitProcess(45);
    w=CreateWindow("KeyHold","Actual key events",WS_CAPTION|WS_SYSMENU,
                   88,74,240,160,NULL,NULL,cls.hInstance,NULL);
    if(!w)ExitProcess(46);
    ShowWindow(w,5);
    if(!UpdateWindow(w))ExitProcess(47);
    while(GetMessage(&m,NULL,0,0)>0) {
        BOOL translated=TranslateMessage(&m);
        if(m.message==WM_KEYUP&&translated)ExitProcess(48);
        DispatchMessage(&m);
    }
    ExitProcess((UINT)m.wParam);
}
