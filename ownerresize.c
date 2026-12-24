/* Original bounded same-origin owned main-window sizing witness. */
#include "win32.h"
#define WM_COMMAND 0x0111u
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define EM_SETSEL 0x00b1u
#define EM_GETSEL 0x00b0u
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 125u
#define X 88
#define Y 74
#ifdef WITH_MENU
#define DY 18
#define FINISH 4
#else
#define DY 0
#define FINISH 3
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
static unsigned width=280,height=220,phase,sizes,paints,paint_phase,updates,changes,menus;
static DWORD first,last;
static char got[16];
static void __attribute__((noinline)) need(int ok,unsigned status){if(!ok)ExitProcess(status);}
static void client(HWND w)
{
    RECT r;POINT p;
    need(GetClientRect(w,&r),10);
    need(!r.left&&!r.top,11);
    need(r.right==(int)width-4&&r.bottom==(int)height-24-DY,12);
    p.x=X+2;p.y=Y+22+DY;
    need(ScreenToClient(w,&p),13);need(!p.x&&!p.y,14);
    p.x=X+width-3;p.y=Y+height-3;
    need(ScreenToClient(w,&p),15);
    need(p.x==(int)width-5&&p.y==(int)height-25-DY,16);
}
static void verifychild(HWND w,unsigned cw,unsigned ch)
{
    RECT r;POINT p;
    need(GetClientRect(child,&r),17);
    need(r.right==(int)cw-2&&r.bottom==(int)ch-2,18);
    p.x=X+15;p.y=Y+43+DY;
    need(ScreenToClient(child,&p),19);need(!p.x&&!p.y,20);
    p.x=12;p.y=20;need(ChildWindowFromPoint(w,p)==child,21);
    p.x=12+cw;p.y=20;need(ChildWindowFromPoint(w,p)==w,22);
    need(GetFocus()==child,23);
}
static void text(const char *s,unsigned n,DWORD selection)
{
    got[15]='!';need(GetWindowTextA(child,got,sizeof got)==n,24);
    need(!lstrcmpA(got,s)&&got[15]=='!',25);
    first=last=0xffffffffu;
    SendMessageA(child,EM_GETSEL,(WPARAM)&first,(LPARAM)&last);
    need(first==selection&&last==selection,26);
}
static void refused(HWND w)
{
    unsigned before=sizes;
    need(!MoveWindow(99,X,Y,width,height,TRUE),27);
    need(!MoveWindow(w,X+1,Y,width,height,TRUE),28);
    need(!MoveWindow(w,X,Y+1,width,height,TRUE),28);
    need(!MoveWindow(w,X,Y,width,height,FALSE),29);
    need(!MoveWindow(w,X,Y,127,220,TRUE),30);
    need(!MoveWindow(w,X,Y,280,79,TRUE),30);
    need(!MoveWindow(w,X,Y,553,220,TRUE),31);
    need(!MoveWindow(w,X,Y,280,407,TRUE),31);
    need(!MoveWindow(w,X,Y,-1,220,TRUE),32);
    need(sizes==before,33);client(w);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        child=CreateWindowExA(0,"EDIT","Alpha",EDIT_STYLE,12,20,180,78,w,EDIT_ID,module,0);
        need(child!=0,34);return 0;
    }
    if(m==WM_SIZE){
        need(!wp,35);need(LOWORD(lp)==width-4u,36);
        need(HIWORD(lp)==height-24u-DY,36);client(w);
        if(sizes){
            need(phase==sizes,37);need(GetFocus()==child,38);
            need(!MoveWindow(w,X,Y,320,230,TRUE),39);
            need(MoveWindow(child,12,20,width-52,96,TRUE),40);
            verifychild(w,width-52,96);text("Alpha",5,5);
        }
        ++sizes;return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HGDIOBJ old;
        COLORREF color=phase==0?RGB(255,87,87):phase==1?RGB(87,255,255):
                      phase==2?RGB(255,87,255):phase==3?RGB(87,255,87):RGB(255,255,87);
        HBRUSH b=CreateSolidBrush(color);
        unsigned cw=width-4,ch=height-24-DY;
        need(d&&b,41);need(ps.rcPaint.right==(int)cw&&ps.rcPaint.bottom==(int)ch,42);
        need(!MoveWindow(w,X,Y,320,230,TRUE),43);
        old=SelectObject(d,b);need(old!=0,44);
        need(PatBlt(d,cw-40,ch-30,32,22,PATCOPY),45);
        need(PatBlt(d,cw-1,ch-1,1,1,PATCOPY),46);
        need(!PatBlt(d,cw,ch-1,1,1,PATCOPY),47);
        need(!PatBlt(d,cw-1,ch,1,1,PATCOPY),47);
        need(SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),48);
        ++paints;paint_phase=phase;return 0;
    }
    if(m==WM_COMMAND){
#ifdef WITH_MENU
        if(!lp){
            need(wp==401&&phase==3&&!menus,49);
            ++menus;phase=4;InvalidateRect(w,0,FALSE);return 0;
        }
#endif
        need(phase==2&&LOWORD(wp)==EDIT_ID&&(HWND)lp==child,50);
        text("Alphax",6,6);
        if(HIWORD(wp)==EN_UPDATE&&!updates){++updates;return 0;}
        if(HIWORD(wp)==EN_CHANGE&&updates==1&&!changes){
            ++changes;phase=3;InvalidateRect(w,0,FALSE);return 0;
        }
        ExitProcess(51);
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
    "SizedOwner"};
void entry(void)
{
    HWND w;MSG msg;unsigned before;
    cls.hInstance=module=GetModuleHandleA(0);need(RegisterClass(&cls),52);
    w=CreateWindow("SizedOwner","Owned resize witness",WS_CAPTION|WS_SYSMENU,
                   X,Y,width,height,0,0,module,0);
    need(w&&sizes==1,53);
    need(!MoveWindow(w,X,Y,360,260,TRUE),54);
    ShowWindow(w,5);need(UpdateWindow(w)&&SetFocus(child)==w,55);
    SendMessageA(child,EM_SETSEL,5,5);text("Alpha",5,5);
    client(w);verifychild(w,180,78);refused(w);
    while(GetMessage(&msg,0,0,0)>0){
        TranslateMessage(&msg);DispatchMessage(&msg);
        if(msg.hwnd==child&&msg.message==WM_KEYDOWN){
            if(msg.wParam==0x70u&&phase==0){
                before=paints;phase=1;width=360;height=260;
                need(MoveWindow(w,X,Y,width,height,TRUE),57);
                need(sizes==2&&paints>before&&paint_phase==phase,58);
                client(w);verifychild(w,width-52,96);text("Alpha",5,5);refused(w);
                need(MoveWindow(w,X,Y,width,height,TRUE)&&sizes==2,56);
            }else if(msg.wParam==0x74u&&phase==1){
                need(!MoveWindow(w,X,Y,260,200,TRUE)&&sizes==2,59);
                client(w);verifychild(w,width-52,96);
                need(MoveWindow(child,12,20,120,64,TRUE),60);
#ifdef WITH_MENU
                need(MoveWindow(child,12,20,48,22,TRUE),61);
                need(!MoveWindow(w,X,Y,150,80,TRUE)&&sizes==2,62);
#endif
                before=paints;phase=2;width=260;height=200;
                need(MoveWindow(w,X,Y,width,height,TRUE),63);
                need(sizes==3&&paints>before&&paint_phase==phase,64);
                client(w);verifychild(w,width-52,96);text("Alpha",5,5);refused(w);
            }else if(msg.wParam==27){
                need(phase==FINISH&&sizes==3&&updates==1&&changes==1,65);
#ifdef WITH_MENU
                need(menus==1,66);
#endif
                DestroyWindow(child);DestroyWindow(w);
                need(!MoveWindow(w,X,Y,280,220,TRUE),67);
            }
        }
    }
    ExitProcess((UINT)msg.wParam);
}
