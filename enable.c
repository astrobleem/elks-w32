/* Original PE32 witness: disable/re-enable the one owned EDIT control. */
#include "win32.h"
#define WM_COMMAND 0x0111u
#define WM_CHAR 0x0102u
#define WM_SETTEXT 0x000cu
#define EM_GETSEL 0x00b0u
#define EM_SETSEL 0x00b1u
#define EM_GETMODIFY 0x00b8u
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 125u
extern BOOL WINAPI EnableWindow(HWND,BOOL);
extern DWORD WINAPI GetLastError(void);
extern HWND WINAPI ChildWindowFromPoint(HWND,POINT);
extern HWND WINAPI SetFocus(HWND);
extern HWND WINAPI GetFocus(void);
extern UINT WINAPI GetWindowTextA(HWND,char*,int);
extern int WINAPI lstrcmpA(const char*,const char*);
extern LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM);
static HINSTANCE module;
static HWND child;
static DWORD first,last;
static char got[40];
static unsigned phase,updates,changes,menu_checked;
static void need(int ok,UINT status){if(!ok)ExitProcess(status);}
static DWORD item(UINT m,WPARAM wp,LPARAM lp){return (DWORD)SendMessageA(child,m,wp,lp);}
static void sel(DWORD a,DWORD b)
{
    first=last=0xffffffffu;
    need(item(EM_GETSEL,(WPARAM)&first,(LPARAM)&last)==((b<<16)|a)&&first==a&&last==b,30);
}
static void exact(const char *text,unsigned len)
{
    got[39]='!';
    need(GetWindowTextA(child,got,sizeof got)==len&&!lstrcmpA(got,text)&&got[39]=='!',31);
}
static void disabled(HWND w)
{
    POINT p;p.x=12;p.y=20;
    need(GetFocus()==w&&!SetFocus(child)&&GetLastError()==87&&GetFocus()==w,32);
    need(ChildWindowFromPoint(w,p)==child&&!item(EM_GETMODIFY,0,0)&&!updates&&!changes,33);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        child=CreateWindowExA(0,"EDIT","Alpha\r\nBeta",EDIT_STYLE,12,20,220,96,w,EDIT_ID,module,NULL);
        need(!!child,34);return 0;
    }
    if(m==WM_COMMAND){
#ifdef WITH_MENU
        if(!lp&&wp==401u){
            need(phase==1&&GetFocus()==w&&!menu_checked,35);
            menu_checked=1;disabled(w);sel(1,4);return 0;
        }
#endif
        need(phase==3&&LOWORD(wp)==EDIT_ID&&(HWND)lp==child&&GetFocus()==child,36);
        exact("bProgram\r\nBeta",14);sel(1,1);
        if(HIWORD(wp)==EN_UPDATE&&!updates){++updates;return 0;}
        if(HIWORD(wp)==EN_CHANGE&&updates==1&&!changes){++changes;phase=4;InvalidateRect(w,NULL,FALSE);return 0;}
        ExitProcess(37);
    }
    if(m==WM_KEYDOWN){
        if(wp=='X'&&phase==1)return 0;
        if(wp==0x74u&&phase==2){
            disabled(w);sel(2,5);
            need(EnableWindow(child,TRUE)&&!EnableWindow(child,TRUE)&&GetFocus()==w,38);
            exact("Program\r\nBeta",13);sel(2,5);phase=3;InvalidateRect(w,NULL,FALSE);return 0;
        }
        ExitProcess(39);
    }
    if(m==WM_CHAR&&wp=='x'){
        need(phase==1,40);
#ifdef WITH_MENU
        need(menu_checked==1,41);
#endif
        disabled(w);sel(1,4);exact("Alpha\r\nBeta",11);
        /* A programmatic text message is not a user edit. Remains legal. */
        need(item(WM_SETTEXT,0,(LPARAM)"Program\r\nBeta"),42);
        exact("Program\r\nBeta",13);item(EM_SETSEL,2,5);
        disabled(w);sel(2,5);
        phase=2;InvalidateRect(w,NULL,FALSE);return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&b,43);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),44);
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
    "EnabledEdit"};
void entry(void)
{
    HWND w;MSG msg;
    cls.hInstance=module=GetModuleHandleA(NULL);need(RegisterClass(&cls)!=0,45);
    w=CreateWindow("EnabledEdit","Owned EDIT enable state",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(!!w,46);ShowWindow(w,5);need(UpdateWindow(w)&&SetFocus(child)==w,47);
    need(!EnableWindow(child,TRUE),48);
    need(!EnableWindow(w,FALSE)&&EnableWindow(w,FALSE)&&!GetFocus(),53);
    need(EnableWindow(w,TRUE)&&!EnableWindow(w,TRUE)&&GetFocus()==child,54);
    need(!EnableWindow(99,TRUE)&&GetLastError()==1400,49);
    item(EM_SETSEL,1,4);sel(1,4);exact("Alpha\r\nBeta",11);
    while(GetMessage(&msg,NULL,0,0)>0){
        TranslateMessage(&msg);DispatchMessage(&msg);
        if(msg.hwnd==child&&msg.message==WM_KEYDOWN){
            if(msg.wParam==0x70u&&phase==0){
                need(!EnableWindow(child,FALSE)&&EnableWindow(child,FALSE),50);
                /* Parent reenable cannot independently enable its disabled EDIT. */
                need(!EnableWindow(w,FALSE)&&EnableWindow(w,FALSE)&&!GetFocus(),55);
                need(EnableWindow(w,TRUE)&&!EnableWindow(w,TRUE)&&GetFocus()==w,56);
                disabled(w);sel(1,4);exact("Alpha\r\nBeta",11);
                phase=1;InvalidateRect(w,NULL,FALSE);
            } else if(msg.wParam==27){
                need(phase==4&&updates==1&&changes==1&&item(EM_GETMODIFY,0,0),51);
                need(DestroyWindow(child)&&!EnableWindow(child,TRUE)&&GetLastError()==1400,52);
                DestroyWindow(w);
            }
        }
    }
    ExitProcess((UINT)msg.wParam);
}
