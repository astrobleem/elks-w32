/* Independently authored PE32 window with actual enabled/disabled caption. */
#include "win32.h"
#define WM_SYSCOMMAND 0x0112u
#define SC_CLOSE 0xf060u
#define MF_GRAYED 1u
#define MF_DISABLED 2u
#define MF_BYPOSITION 0x400u
typedef struct {
    UINT cbSize,style;LRESULT (WINAPI *proc)(HWND,UINT,WPARAM,LPARAM);
    int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HANDLE hIcon,hCursor;
    HBRUSH hbrBackground;const char *menu,*className;HANDLE iconSmall;
} WNDCLASSEX;
extern unsigned short WINAPI RegisterClassExA(const WNDCLASSEX*);
extern HANDLE WINAPI LoadCursorA(HINSTANCE,const char*);
extern HANDLE WINAPI GetMenu(HWND);
extern HANDLE WINAPI GetSubMenu(HANDLE,int);
extern HANDLE WINAPI GetSystemMenu(HWND,BOOL);
extern UINT WINAPI EnableMenuItem(HANDLE,UINT,UINT);
extern DWORD WINAPI CheckMenuItem(HANDLE,UINT,UINT);
static unsigned phase,system_closes,closes;
static HANDLE menu,old;
static void need(int ok,UINT code){if(!ok)ExitProcess(code);}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        need(!GetMenu(w)&&!GetSystemMenu((HWND)2,FALSE)&&!GetSystemMenu((HWND)0xffff,TRUE),20);
        menu=GetSystemMenu(w,FALSE);need(menu&&GetSystemMenu(w,FALSE)==menu,21);
        need(!GetSubMenu(menu,0)&&CheckMenuItem(menu,SC_CLOSE,0)==0xffffffffu,22);
        need(EnableMenuItem(menu,0xf010u,0)==0xffffffffu&&
             EnableMenuItem(menu,0,MF_BYPOSITION)==0xffffffffu,23);
        need(EnableMenuItem(menu,SC_CLOSE,MF_GRAYED)==0,24);
        return 0;
    }
    if(m==WM_KEYDOWN){
        if(wp==0x70u&&phase==0){
            need(EnableMenuItem(menu,SC_CLOSE,MF_DISABLED)==MF_GRAYED,25);
            need(!DefWindowProc(w,WM_SYSCOMMAND,SC_CLOSE,0)&&!closes&&!system_closes,26);
            phase=1;
        }else if(wp==0x74u&&phase==1){
            need(EnableMenuItem(menu,SC_CLOSE,0)==MF_DISABLED,27);phase=2;
        }else if(wp==0x75u&&phase==2){
            need(EnableMenuItem(menu,SC_CLOSE,MF_GRAYED)==0,28);phase=3;
        }else if(wp==0x76u&&phase==3){
            old=menu;need(!GetSystemMenu(w,TRUE)&&EnableMenuItem(old,SC_CLOSE,0)==0xffffffffu,29);
            menu=GetSystemMenu(w,FALSE);need(menu&&menu!=old&&GetSystemMenu(w,FALSE)==menu,30);
            need(EnableMenuItem(menu,SC_CLOSE,0)==0,31);phase=4;
        }else ExitProcess(32);
        need(!closes&&!system_closes&&InvalidateRect(w,NULL,FALSE),33);return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ oldbrush;
        need(d&&b,34);oldbrush=SelectObject(d,b);
        need(oldbrush&&PatBlt(d,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(d,oldbrush)==b&&DeleteObject(b)&&EndPaint(w,&ps),35);
        return 0;
    }
    if(m==WM_SYSCOMMAND){
        need(phase==4&&(wp&0xfff0u)==SC_CLOSE&&!closes&&!system_closes,36);
        ++system_closes;return DefWindowProc(w,m,wp,lp);
    }
    if(m==WM_CLOSE){need(phase==4&&system_closes==1&&!closes,37);++closes;DestroyWindow(w);return 0;}
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASSEX cls={48,0,proc,0,0,0,0,0,6,0,"SystemMenu",0};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=GetModuleHandleA(NULL);cls.hCursor=LoadCursorA(0,(const char*)32512);
    need(cls.hCursor&&RegisterClassExA(&cls),38);
    w=CreateWindow("SystemMenu","Owned system close",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,cls.hInstance,NULL);
    need(w!=0,39);ShowWindow(w,5);need(UpdateWindow(w),40);
    while(GetMessage(&m,NULL,0,0)>0){TranslateMessage(&m);DispatchMessage(&m);}
    need(phase==4&&system_closes==1&&closes==1&&!GetSystemMenu(w,FALSE)&&
         EnableMenuItem(menu,SC_CLOSE,0)==0xffffffffu,41);
    ExitProcess((UINT)m.wParam);
}
