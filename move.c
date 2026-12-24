/* Original PE32 witness: moving/sizing the existing owned multiline EDIT. */
#include "win32.h"
#define WM_COMMAND 0x0111u
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define WM_GETTEXTLENGTH 0x000eu
#define EM_GETSEL 0x00b0u
#define EM_SETSEL 0x00b1u
#define EM_GETMODIFY 0x00b8u
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 124u
#ifdef WITH_MENU
#define DY 18
#else
#define DY 0
#endif
extern BOOL WINAPI MoveWindow(HWND,int,int,int,int,BOOL);
extern BOOL WINAPI ScreenToClient(HWND,POINT*);
extern HWND WINAPI ChildWindowFromPoint(HWND,POINT);
extern HWND WINAPI SetFocus(HWND);
extern HWND WINAPI GetFocus(void);
extern UINT WINAPI GetWindowTextA(HWND,char*,int);
extern LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM);
extern int WINAPI lstrcmpA(const char*,const char*);
static HINSTANCE module;
static HWND child;
static DWORD first,last;
static char got[40];
static unsigned phase,updates,changes;
static const char initial[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ\r\nSecond";
static void need(int ok,UINT status){if(!ok)ExitProcess(status);}
static HWND hit(HWND w,LONG x,LONG y){POINT p;p.x=x;p.y=y;return ChildWindowFromPoint(w,p);}
static void sel(DWORD a,DWORD b)
{
    first=last=0xffffffffu;
    need((DWORD)SendMessageA(child,EM_GETSEL,(WPARAM)&first,(LPARAM)&last)==((b<<16)|a)&&first==a&&last==b,30);
}
static void exact(const char *text,unsigned len)
{
    got[39]='!';
    need(GetWindowTextA(child,got,sizeof got)==len&&!lstrcmpA(got,text)&&got[39]=='!',31);
}
static void verify(HWND w,int x,int y,int width,int height)
{
    RECT r;POINT p;
    need(GetClientRect(w,&r)&&r.right==276&&r.bottom==196-DY,32);
    need(GetClientRect(child,&r)&&r.left==0&&r.top==0&&r.right==width-2&&r.bottom==height-2,33);
    p.x=91+x;p.y=97+DY+y;
    need(ScreenToClient(child,&p)&&!p.x&&!p.y,34);
    need(hit(w,x,y)==child&&hit(w,x+width-1,y+height-1)==child,35);
    need(hit(w,x+width,y)==w&&hit(w,x,y+height)==w,36);
    need(GetFocus()==child,37);
}
static void refused(HWND w)
{
    need(!MoveWindow(w,0,0,200,160,TRUE)&&!MoveWindow(99,0,0,96,48,TRUE)&&
         !MoveWindow(child,-1,0,96,48,TRUE)&&!MoveWindow(child,12,20,47,48,TRUE)&&
         !MoveWindow(child,12,20,96,21,TRUE)&&!MoveWindow(child,200,20,96,48,TRUE)&&
         !MoveWindow(child,12,190,96,48,TRUE)&&!MoveWindow(child,12,20,96,48,FALSE),38);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        child=CreateWindowExA(0,"EDIT",initial,EDIT_STYLE,12,20,220,96,w,EDIT_ID,module,NULL);
        need(!!child,39);return 0;
    }
    if(m==WM_COMMAND){
        need(phase==2&&LOWORD(wp)==EDIT_ID&&(HWND)lp==child&&GetFocus()==child,40);
        exact("ABCDEFGHIJKLMNOPQRSTxYZ\r\nSecond",31);sel(21,21);
        if(HIWORD(wp)==EN_UPDATE&&!updates){++updates;return 0;}
        if(HIWORD(wp)==EN_CHANGE&&updates==1&&!changes){++changes;phase=3;InvalidateRect(w,NULL,FALSE);return 0;}
        ExitProcess(41);
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&b,42);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,150,8*(phase+1),12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),43);
        return 0;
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
    "MovedEdit"};
void entry(void)
{
    HWND w;MSG msg;
    cls.hInstance=module=GetModuleHandleA(NULL);need(RegisterClass(&cls)!=0,44);
    w=CreateWindow("MovedEdit","Move owned EDIT",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(!!w,45);ShowWindow(w,5);need(UpdateWindow(w)&&SetFocus(child)==w,46);
    SendMessageA(child,EM_SETSEL,20,24);
    sel(20,24);exact(initial,34);verify(w,12,20,220,96);refused(w);verify(w,12,20,220,96);
    while(GetMessage(&msg,NULL,0,0)>0){
        TranslateMessage(&msg);DispatchMessage(&msg);
        if(msg.hwnd==child&&msg.message==WM_KEYDOWN){
            if(msg.wParam==0x70u&&phase==0){
                need(MoveWindow(child,80,42,96,48,TRUE),47);
                verify(w,80,42,96,48);sel(20,24);exact(initial,34);
                need(!SendMessageA(child,EM_GETMODIFY,0,0)&&hit(w,12,20)==w,48);
                refused(w);verify(w,80,42,96,48);
                need(MoveWindow(child,80,42,96,48,TRUE),49);
                phase=1;InvalidateRect(w,NULL,FALSE);
            } else if(msg.wParam==0x74u&&phase==1){
                need(MoveWindow(child,20,10,240,120,TRUE),50);
                verify(w,20,10,240,120);sel(20,24);exact(initial,34);
                need(!SendMessageA(child,EM_GETMODIFY,0,0),51);
                phase=2;InvalidateRect(w,NULL,FALSE);
            } else if(msg.wParam==27){
                need(phase==3&&updates==1&&changes==1&&SendMessageA(child,EM_GETMODIFY,0,0),52);
                DestroyWindow(child);
                need(!MoveWindow(child,0,0,96,48,TRUE)&&hit(w,20,10)==w,53);
                DestroyWindow(w);
            }
        }
    }
    ExitProcess((UINT)msg.wParam);
}
