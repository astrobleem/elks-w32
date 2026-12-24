/* One original PE32 witness of screen measurement and common DC lifetimes.
 * A real keyboard action changes a client rectangle without WM_PAINT. */
#include "win32.h"
static int painted;
static void draw(HWND w,COLORREF color)
{
    HDC d=GetDC(w);
    HBRUSH b;
    if(!d||GetDC(w)||ReleaseDC(NULL,d))ExitProcess(10);
    b=CreateSolidBrush(color);
    if(!b||SelectObject(d,b)!=GetStockObject(WHITE_BRUSH))ExitProcess(11);
    if(DeleteObject(b)||!PatBlt(d,35,28,70,60,PATCOPY))ExitProcess(12);
    if(!ReleaseDC(w,d)||ReleaseDC(w,d))ExitProcess(13);
    if(PatBlt(d,35,28,70,60,WHITENESS)||!DeleteObject(b))ExitProcess(14);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    PAINTSTRUCT p;
    HDC d;
    if(m==WM_PAINT) {
        d=BeginPaint(w,&p);
        if(!d||GetDC(w)||ReleaseDC(w,d))ExitProcess(15);
        if(!PatBlt(d,0,0,236,136,BLACKNESS))ExitProcess(16);
        if(!EndPaint(w,&p))ExitProcess(17);
        draw(w,RGB(255,87,87));
        painted=1;
        return 0;
    }
    if(m==WM_KEYDOWN) {
        if(wp==27){DestroyWindow(w);return 0;}
        if(wp=='A'&&painted)draw(w,RGB(87,255,255));
        return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"DCWitness"};
void entry(void)
{
    HWND w;
    HDC d;
    MSG m;
    TEXTMETRIC tm;
    if(GetSystemMetrics(SM_CXSCREEN)!=640||GetSystemMetrics(SM_CYSCREEN)!=480||
       GetSystemMetrics(SM_CYCAPTION)!=20||GetSystemMetrics(999))ExitProcess(1);
    d=GetDC(NULL);
    if(!d||GetDC(NULL)||!SelectObject(d,GetStockObject(SYSTEM_FIXED_FONT)))ExitProcess(2);
    if(!GetTextMetrics(d,&tm)||tm.tmAveCharWidth!=6||tm.tmHeight!=13||
       GetDeviceCaps(d,HORZRES)!=640||GetDeviceCaps(d,VERTRES)!=480||
       GetDeviceCaps(d,NUMCOLORS)!=16)ExitProcess(3);
    if(PatBlt(d,0,0,1,1,WHITENESS)||ReleaseDC(1,d))ExitProcess(4);
    if(!ReleaseDC(NULL,d)||ReleaseDC(NULL,d)||GetTextMetrics(d,&tm))ExitProcess(5);
    cls.hInstance=GetModuleHandleA(NULL);
    if(!RegisterClass(&cls))ExitProcess(6);
    w=CreateWindow("DCWitness","Common DC witness",WS_CAPTION|WS_SYSMENU,
                   88,74,240,160,NULL,NULL,cls.hInstance,NULL);
    if(!w)ExitProcess(7);
    ShowWindow(w,5);
    while(GetMessage(&m,NULL,0,0)>0)DispatchMessage(&m);
    ExitProcess((UINT)m.wParam);
}
