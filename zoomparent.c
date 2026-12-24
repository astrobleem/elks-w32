/* Original parent-focus witness, no new imports required by old baseline. */
#include "win32.h"
extern BOOL WINAPI ScreenToClient(HWND,POINT*);
static unsigned x=88,y=74,width=280,height=220,phase,sizes,paints;
static void __attribute__((noinline)) need(int ok,unsigned code){if(!ok)ExitProcess(code);}
static void geometry(HWND w)
{
    RECT r;POINT p;
    need(GetClientRect(w,&r),10);
    need(r.right==(int)width-4&&r.bottom==(int)height-24,11);
    p.x=x+2;p.y=y+22;need(ScreenToClient(w,&p)&&!p.x&&!p.y,12);
    need(!IsIconic(w),13);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_SIZE){
        need(wp==(phase==1?2u:0u),14);
        need(LOWORD(lp)==width-4u&&HIWORD(lp)==height-24u,15);geometry(w);
        need(sizes==phase,16);++sizes;return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HGDIOBJ old;
        HBRUSH b=CreateSolidBrush(phase==0?RGB(255,87,87):phase==1?RGB(87,255,255):RGB(255,87,255));
        need(d&&b,17);old=SelectObject(d,b);
        need(old&&PatBlt(d,width-44,height-54,32,22,PATCOPY),18);
        need(PatBlt(d,width-5,height-25,1,1,PATCOPY),19);
        need(SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),20);
        ++paints;return 0;
    }
    if(m==WM_KEYDOWN){
        unsigned before=paints;
        if(wp==0x70u&&phase==0){
            phase=1;x=y=0;width=640;height=480;need(ShowWindow(w,3),21);
            need(sizes==2&&paints>before,22);geometry(w);return 0;
        }
        if(wp==0x74u&&phase==1){
            phase=2;x=88;y=74;width=280;height=220;need(ShowWindow(w,9),23);
            need(sizes==3&&paints>before,24);geometry(w);return 0;
        }
        if(wp==27){need(phase==2,25);DestroyWindow(w);return 0;}
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"ZoomParent"};
void entry(void)
{
    HWND w;MSG msg;cls.hInstance=GetModuleHandleA(0);need(RegisterClass(&cls),26);
    w=CreateWindow("ZoomParent","Owned maximize witness",WS_CAPTION|WS_SYSMENU,
                   x,y,width,height,0,0,cls.hInstance,0);
    need(w&&sizes==1,27);ShowWindow(w,5);need(UpdateWindow(w),28);
    while(GetMessage(&msg,0,0,0)>0)DispatchMessage(&msg);
    ExitProcess(0);
}
