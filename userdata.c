/* Original PE32: independent owned parent/EDIT application data lifetimes. */
#include "win32.h"
#define WM_NCCREATE 0x81u
#define WM_NCDESTROY 0x82u
#define GWL_USERDATA -21
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 125u
#define P1 0xf1234567u
#define P2 0x89abcdefu
#define P3 0xffffffffu
#define C1 0x81234567u
#define C2 0x2345fedcu
#define APP_ERROR 0x21234567u
extern LONG WINAPI GetWindowLongA(HWND,int);
extern LONG WINAPI SetWindowLongA(HWND,int,LONG);
extern void WINAPI SetLastError(DWORD);
extern DWORD WINAPI GetLastError(void);
extern HWND WINAPI SetFocus(HWND);
extern HWND WINAPI GetFocus(void);
extern int WINAPI GetDlgCtrlID(HWND);
extern UINT WINAPI GetWindowTextA(HWND,char*,int);
extern int WINAPI lstrcmpA(const char*,const char*);
extern BOOL WINAPI PatBlt(HDC,int,int,int,int,DWORD);
static HINSTANCE module;
static HWND child;
static unsigned cycle,changed,closed;
static char text[32];
static void need(int ok,UINT code){if(!ok)ExitProcess(code);}
static DWORD get(HWND w){return (DWORD)GetWindowLongA(w,GWL_USERDATA);}
static DWORD set(HWND w,DWORD v){return (DWORD)SetWindowLongA(w,GWL_USERDATA,(LONG)v);}
static DWORD parent_value(void){return changed?P2:P1;}
static DWORD child_value(void){return changed?C2:C1;}
static void invalid(HWND w)
{
    SetLastError(0);need(!get(w)&&GetLastError()==1400,30);
    SetLastError(0);need(!set(w,0)&&GetLastError()==1400,31);
}
static void exact(HWND w)
{
    need(get(w)==parent_value(),32);
    need(get(child)==child_value(),33);
    need(GetDlgCtrlID(child)==EDIT_ID,34);
    need(GetWindowTextA(child,text,sizeof text)==5&&!lstrcmpA(text,"Alpha"),35);
}
static void first(HWND w,DWORD value)
{
    SetLastError(APP_ERROR);
    need(!get(w)&&GetLastError()==APP_ERROR,36);
    need(!set(w,value)&&GetLastError()==APP_ERROR,37);
    need(get(w)==value,38);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_NCCREATE){
        /* A newly created parent is already the legitimate owned handle. */
        first(w,P1);return 1;
    }
    if(m==WM_CREATE){
        child=CreateWindowExA(0,"EDIT","Alpha",EDIT_STYLE,12,20,220,96,w,EDIT_ID,module,NULL);
        need(child!=0,39);first(child,C1);
        SetLastError(0);
        need(!SetWindowLongA(w,-4,0)&&GetLastError()==50,40); /* no subclassing */
        SetLastError(0);
        need(!GetWindowLongA(child,-16)&&GetLastError()==50,41); /* no style access */
        SetLastError(0);
        need(!SetWindowLongA(child,-16,0)&&GetLastError()==50,42);
        invalid(99);exact(w);return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC dc=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        exact(w);
        need(dc&&b,43);old=SelectObject(dc,b);
        need(old&&PatBlt(dc,12,130,8*(1+changed+2*cycle),12,PATCOPY),44);
        need(SelectObject(dc,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),45);
        return 0;
    }
    if(m==WM_KEYDOWN){
        if(wp=='A'&&!cycle&&!changed){
            need(GetFocus()==w,46);
            SetLastError(APP_ERROR);need(set(w,P2)==P1&&GetLastError()==APP_ERROR,47);
            SetLastError(0);need(set(child,0)==C1&&GetLastError()==0,48);
            need(!get(child)&&GetLastError()==0,49);
            need(!set(child,C2)&&GetLastError()==0,50);
            changed=1;exact(w);InvalidateRect(w,NULL,FALSE);return 0;
        }
        if((wp==0x74u&&!cycle&&changed)||(wp==27&&cycle&&!changed)){
            exact(w);need(DestroyWindow(child),51);invalid(child);
            need(get(w)==parent_value(),52);
            need(DestroyWindow(w),53);return 0;
        }
        ExitProcess(54);
    }
    if(m==WM_DESTROY){
        /* Parent data remains accessible throughout its own destruction. */
        need(get(w)==parent_value(),55);invalid(child);
        if(cycle)PostQuitMessage(0);
        return 0;
    }
    if(m==WM_NCDESTROY){
        need(get(w)==parent_value(),56);
        need(set(w,P3)==parent_value()&&get(w)==P3,57);
        closed=1;return 0;
    }
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"OwnedData"};
static HWND open_window(void)
{
    HWND w=CreateWindow("OwnedData","Owned window data",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(w!=0,58);ShowWindow(w,5);
    need(UpdateWindow(w),59);SetFocus(w);need(GetFocus()==w,60);
    exact(w);return w;
}
void entry(void)
{
    HWND w;MSG m;
    SetLastError(APP_ERROR);need(GetLastError()==APP_ERROR,61);
    invalid(0);invalid(1);invalid(99);
    cls.hInstance=module=GetModuleHandleA(NULL);
    need(RegisterClass(&cls)!=0,62);
    w=open_window();
    while(GetMessage(&m,NULL,0,0)>0){
        DispatchMessage(&m);
        if(closed&&!cycle){
            /* No stale data is observable between the two real lifetimes. */
            invalid(w);invalid(child);cycle=1;changed=closed=0;
            w=open_window();
        }
    }
    need(cycle==1&&closed==1&&!changed,63);
    invalid(w);invalid(child);
    ExitProcess((UINT)m.wParam);
}
