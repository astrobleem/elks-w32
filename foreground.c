/* Original PE32 owned top-level foreground and actual keyboard witness. */
#include "win32.h"
#define EDIT_STYLE 0x508010c4u
#define WM_CHAR 0x0102u
#define EDIT_ID 125u
extern BOOL WINAPI SetForegroundWindow(HWND);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI SetFocus(HWND);
extern UINT WINAPI GetWindowTextA(HWND,char*,int);
extern int WINAPI lstrcmpA(const char*,const char*);
static HINSTANCE module;
static HWND child;
static unsigned phase,lost,ticks;
static char got[16];
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static void exact(const char *s,unsigned len)
{
    got[15]='!';
    need(GetWindowTextA(child,got,sizeof got)==len&&!lstrcmpA(got,s)&&got[15]=='!',10);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        child=CreateWindowExA(0,"EDIT","Alpha",EDIT_STYLE,12,20,220,70,w,EDIT_ID,module,NULL);
        need(child!=0,11);return 0;
    }
    if(m==WM_TIMER){
        need(wp==1,12);
#ifdef COVER_WITNESS
        if(phase==0){
            if(++ticks>15)ExitProcess(13);
            if(GetFocus())return 0;
            need(!SetForegroundWindow(0)&&!SetForegroundWindow(child)&&!SetForegroundWindow(1234)&&!GetFocus(),14);
            phase=1;lost=0;return 0;
        }
        if(phase==1){
            need(!GetFocus(),15);
            if(++lost<2)return 0;
            need(SetForegroundWindow(w)&&GetFocus()==w,16);
            phase=2;need(KillTimer(w,1),17);InvalidateRect(w,NULL,FALSE);return 0;
        }
#endif
        ExitProcess(18);
    }
    if(m==WM_KEYDOWN){
        if(wp=='A'&&phase==2){
            need(GetFocus()==w,19);phase=3;InvalidateRect(w,NULL,FALSE);return 0;
        }
        if(wp==27){need(phase==4,20);DestroyWindow(w);return 0;}
        ExitProcess(21);
    }
    if(m==WM_CHAR&&wp=='a'){
        need(phase==3&&GetFocus()==w,22);need(SetFocus(child)==w&&GetFocus()==child,23);
        need(SetForegroundWindow(w)&&GetFocus()==child,24);
        phase=4;InvalidateRect(w,NULL,FALSE);return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HBRUSH b=CreateSolidBrush(phase<2?RGB(255,255,87):phase==2?RGB(87,255,255):RGB(87,255,87));
        HGDIOBJ old;
        need(d&&b,25);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,112,120,22,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),26);
        return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"Foreground"};
void entry(void)
{
    HWND w;MSG msg;
    cls.hInstance=module=GetModuleHandleA(NULL);need(RegisterClass(&cls)!=0,27);
    need(!SetForegroundWindow(0)&&!SetForegroundWindow(1234),28);
    w=CreateWindow("Foreground","Owned foreground",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(w&&!SetForegroundWindow(w)&&!SetForegroundWindow(child),29);
    ShowWindow(w,5);need(UpdateWindow(w)&&GetFocus()==w,30);
    need(SetForegroundWindow(w)&&GetFocus()==w,31);
    need(SetFocus(child)==w&&GetFocus()==child,32);
    need(SetForegroundWindow(w)&&GetFocus()==child,33);
    need(!SetForegroundWindow(child)&&!SetForegroundWindow(1234)&&GetFocus()==child,34);
    ShowWindow(w,6);need(!SetForegroundWindow(w)&&!GetFocus(),35);
    ShowWindow(w,9);need(UpdateWindow(w)&&SetForegroundWindow(w)&&GetFocus()==w,36);
    exact("Alpha",5);
#ifdef COVER_WITNESS
    need(SetTimer(w,1,1000,NULL)==1,37);InvalidateRect(w,NULL,FALSE);
#else
    phase=2;InvalidateRect(w,NULL,FALSE);
#endif
    while(GetMessage(&msg,NULL,0,0)>0){
        TranslateMessage(&msg);DispatchMessage(&msg);
        if(msg.hwnd==child&&msg.message==WM_KEYDOWN&&msg.wParam==27){
            need(phase==4&&GetFocus()==child,38);
            exact("bAlpha",6);need(DestroyWindow(child),39);need(!SetForegroundWindow(child),40);
            DestroyWindow(w);
        }
    }
    need(!SetForegroundWindow(w)&&!GetFocus(),41);ExitProcess((UINT)msg.wParam);
}
