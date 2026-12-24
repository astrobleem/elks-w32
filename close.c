/* Real close-box mouse release must pass the standard system-close and window-close
 * callbacks before ordinary cleanup. A bare F4 must not close. */
#include "win32.h"
#define WM_SYSCOMMAND 0x112
#define SC_CLOSE 0xf060
static unsigned requested,closed;
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    PAINTSTRUCT ps;
    HDC d;
    if(m==WM_PAINT) {
        d=BeginPaint(w,&ps);
        if(!d||!PatBlt(d,20,20,100,40,BLACKNESS)||!EndPaint(w,&ps))ExitProcess(5);
        return 0;
    }
    if(m==WM_SYSCOMMAND) {
        if(wp!=SC_CLOSE||requested||closed)ExitProcess(6);
        requested=1;
        return DefWindowProc(w,m,wp,lp);
    }
    if(m==WM_CLOSE) {
        if(requested!=1||closed)ExitProcess(7);
        closed=1;
        return DefWindowProc(w,m,wp,lp);
    }
    if(m==WM_DESTROY) {
        if(requested!=1||closed!=1)ExitProcess(8);
        PostQuitMessage(0);return 0;
    }
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"CloseWitness"};
void entry(void)
{
    HWND w;
    MSG m;
    cls.hInstance=GetModuleHandleA(NULL);
    if(!RegisterClass(&cls))ExitProcess(1);
    w=CreateWindow("CloseWitness","Real system close",WS_CAPTION|WS_SYSMENU,
                   88,74,240,160,NULL,NULL,cls.hInstance,NULL);
    if(!w)ExitProcess(2);
    ShowWindow(w,5);
    while(GetMessage(&m,NULL,0,0)>0)DispatchMessage(&m);
    if(!requested||!closed)ExitProcess(3);
    ExitProcess((UINT)m.wParam);
}
