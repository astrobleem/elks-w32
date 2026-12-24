/* Original PE32 witness: owned parent and EDIT coordinate conversion/hit-test. */
#include "win32.h"
#define EDIT_STYLE 0x508010c4u
#ifdef WITH_MENU
#define DY 18
#else
#define DY 0
#endif
extern BOOL WINAPI ScreenToClient(HWND,POINT*);
extern HWND WINAPI ChildWindowFromPoint(HWND,POINT);
extern HWND WINAPI GetLastActivePopup(HWND);
static HWND child;
static HINSTANCE module;
static unsigned phase;
static void need(int ok,UINT s){if(!ok)ExitProcess(s);}
static HWND hit(HWND w,LONG x,LONG y)
{
    POINT p;p.x=x;p.y=y;return ChildWindowFromPoint(w,p);
}
static void convert(HWND w,LONG x,LONG y,LONG a,LONG b)
{
    struct { POINT p; DWORD guard; } r;
    r.p.x=x;r.p.y=y;r.guard=0x12345678u;
    need(ScreenToClient(w,&r.p)&&r.p.x==a&&r.p.y==b&&r.guard==0x12345678u,30);
}
static void invalid(HWND w)
{
    POINT p;p.x=37;p.y=-12;
    need(!ScreenToClient(w,&p)&&p.x==37&&p.y==-12&&!hit(w,0,0)&&!GetLastActivePopup(w),31);
}
static void owned(HWND w)
{
    RECT r;POINT edge;
    need(GetClientRect(w,&r)&&r.left==0&&r.top==0&&r.right==276&&r.bottom==196-DY,32);
    need(GetClientRect(child,&r)&&r.right==218&&r.bottom==94,33);
    convert(w,90,96+DY,0,0);convert(w,88,74,-2,-22-DY);
    convert(w,102,116+DY,12,20);
    convert(child,103,117+DY,0,0);convert(child,102,116+DY,-1,-1);
    convert(child,321,211+DY,218,94);
    need(hit(w,12,20)==child&&hit(w,231,115)==child&&hit(w,232,115)==w&&
         hit(w,12,116)==w&&hit(w,11,20)==w&&hit(w,0,0)==w,34);
    need(hit(w,275,195-DY)==w&&!hit(w,276,20)&&!hit(w,12,196-DY)&&!hit(w,-1,20)&&!hit(w,12,-1),35);
    need(hit(child,0,0)==child&&hit(child,217,93)==child&&!hit(child,218,0)&&!hit(child,-1,0),36);
    need(GetLastActivePopup(w)==w&&GetLastActivePopup(child)==child,37);
    edge.x=(LONG)0x80000000u;edge.y=0;
    need(!ScreenToClient(w,&edge)&&edge.x==(LONG)0x80000000u&&edge.y==0,38);
    invalid(0);invalid(99);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        need(hit(w,12,20)==w&&GetLastActivePopup(w)==w,39);
        child=CreateWindowExA(0,"EDIT","Alpha",EDIT_STYLE,12,20,220,96,w,123,module,NULL);
        need(!!child,40);owned(w);
#ifdef BAD_COORD_INPUT
        ScreenToClient(w,(POINT*)1);ExitProcess(99);
#elif defined(BAD_COORD_OUTPUT)
        {
            static const POINT ro={88,74};
            ScreenToClient(w,(POINT*)&ro);ExitProcess(99);
        }
#endif
        return 0;
    }
    if(m==WM_PAINT){
        POINT p;PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&b,41);old=SelectObject(d,b);p.x=102;p.y=226+DY;
        need(ScreenToClient(w,&p)&&p.x==12&&p.y==130&&old&&PatBlt(d,p.x,p.y,8*(phase+1),12,PATCOPY)&&
             SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),42);
        return 0;
    }
    if(m==WM_KEYDOWN){
        if(wp=='A'){owned(w);phase=1;InvalidateRect(w,NULL,FALSE);return 0;}
        if(wp==27){
            need(phase==1&&DestroyWindow(child),43);
            invalid(child);need(hit(w,12,20)==w&&GetLastActivePopup(w)==w,44);
            DestroyWindow(w);return 0;
        }
        ExitProcess(45);
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,
#ifdef WITH_MENU
    (const char*)1,
#else
    0,
#endif
    "OwnCoords"};
void entry(void)
{
    HWND w;MSG msg;
    cls.hInstance=module=GetModuleHandleA(NULL);
    need(RegisterClass(&cls)!=0,46);
    w=CreateWindow("OwnCoords","Owned coordinates",WS_CAPTION|WS_SYSMENU,
                   88,74,280,220,NULL,NULL,module,NULL);
    need(!!w,47);ShowWindow(w,5);
    while(GetMessage(&msg,NULL,0,0)>0)DispatchMessage(&msg);
    invalid(w);ExitProcess((UINT)msg.wParam);
}
