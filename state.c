/* Exercises real Nano-X map/unmap state and transparent cursor resource
 * assignment/restoration through a genuine PE32 window. */
#include "win32.h"
#define SW_MINIMIZE 6
#define SW_RESTORE 9
#define SIZE_RESTORED 0
#define SIZE_MINIMIZED 1
static unsigned sizes,phase;
static void cursor_test(void)
{
    HANDLE old=SetCursor(NULL);
    if(!old||SetCursor(NULL)||SetCursor(old))ExitProcess(10);
    if(SetCursor(NULL)!=old||SetCursor(old))ExitProcess(11);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    PAINTSTRUCT ps;
    HDC d;
    HBRUSH b;
    HGDIOBJ old;
    if(m==WM_SIZE) {
        if(sizes==0) {
            if(wp!=SIZE_RESTORED||LOWORD(lp)!=236||HIWORD(lp)!=136||IsIconic(w))ExitProcess(1);
        } else if(sizes==1) {
            if(wp!=SIZE_MINIMIZED||lp||!IsIconic(w))ExitProcess(2);
        } else if(sizes==2) {
            if(wp!=SIZE_RESTORED||LOWORD(lp)!=236||HIWORD(lp)!=136||IsIconic(w))ExitProcess(3);
        } else ExitProcess(4);
        ++sizes;return 0;
    }
    if(m==WM_PAINT) {
        if(IsIconic(w))ExitProcess(5);
        d=BeginPaint(w,&ps);
        b=CreateSolidBrush(phase==2?RGB(87,255,255):RGB(255,87,87));
        if(!d||!b)ExitProcess(6);
        old=SelectObject(d,b);
        if(!old||!PatBlt(d,35,28,70,60,PATCOPY)||
           SelectObject(d,old)!=b||!DeleteObject(b)||!EndPaint(w,&ps))ExitProcess(7);
        return 0;
    }
    if(m==WM_KEYDOWN) {
        if(wp=='A'&&!phase) {
            if(!ShowWindow(w,SW_MINIMIZE)||sizes!=2||!IsIconic(w))ExitProcess(8);
            phase=1;
            if(!SetTimer(w,1,2000,NULL))ExitProcess(9);
        } else if(wp==27) {
            if(phase!=2||sizes!=3)ExitProcess(12);
            DestroyWindow(w);
        }
        return 0;
    }
    if(m==WM_TIMER&&phase==1) {
        if(!IsIconic(w)||!KillTimer(w,1))ExitProcess(13);
        phase=2;
        if(!ShowWindow(w,SW_RESTORE)||sizes!=3||IsIconic(w))ExitProcess(14);
        cursor_test();
        if(!UpdateWindow(w))ExitProcess(15);
        return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"StateWitness"};
void entry(void)
{
    HWND w;
    MSG m;
    cls.hInstance=GetModuleHandleA(NULL);
    if(!RegisterClass(&cls))ExitProcess(16);
    w=CreateWindow("StateWitness","Actual window state",WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,
                   88,74,240,160,NULL,NULL,cls.hInstance,NULL);
    if(!w||sizes!=1||IsIconic(w)||IsIconic(NULL))ExitProcess(17);
    ShowWindow(w,5);
    cursor_test();
    if(!UpdateWindow(w))ExitProcess(18);
    while(GetMessage(&m,NULL,0,0)>0)DispatchMessage(&m);
    ExitProcess((UINT)m.wParam);
}
