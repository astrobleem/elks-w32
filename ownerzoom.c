/* Original real owned maximize/restore, focus, child and paint witness. */
#include "win32.h"
#define WM_COMMAND 0x0111u
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define EM_SETSEL 0x00b1u
#define EM_GETSEL 0x00b0u
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 125u
#ifdef FULL_OWNER
#define SX 0
#define SY 0
#define SW 640
#define SH 480
#else
#define SX 88
#define SY 74
#define SW 280
#define SH 220
#endif
#ifdef WITH_MENU
#define DY 18
#define FINISH 4
#else
#define DY 0
#define FINISH 3
#endif
extern BOOL WINAPI MoveWindow(HWND,int,int,int,int,BOOL);
extern BOOL WINAPI IsZoomed(HWND);
extern BOOL WINAPI ScreenToClient(HWND,POINT*);
extern HWND WINAPI ChildWindowFromPoint(HWND,POINT);
extern HWND WINAPI SetFocus(HWND);
extern HWND WINAPI GetFocus(void);
extern UINT WINAPI GetWindowTextA(HWND,char*,int);
extern LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM);
extern int WINAPI lstrcmpA(const char*,const char*);
static HINSTANCE module;
static HWND child;
static unsigned xpos=SX,ypos=SY,width=SW,height=SH,zoomed,phase,sizes,paints,paint_phase,updates,changes,menus;
#ifdef BOX_OWNER
static unsigned commands;
#endif
static DWORD first,last;
static char got[16];
static void __attribute__((noinline)) need(int ok,unsigned status){if(!ok)ExitProcess(status);}
static void client(HWND w)
{
    RECT r;POINT p;
    need(GetClientRect(w,&r),10);
    need(!r.left&&!r.top,11);
    need(r.right==(int)width-4&&r.bottom==(int)height-24-DY,12);
    p.x=xpos+2;p.y=ypos+22+DY;
    need(ScreenToClient(w,&p),13);need(!p.x&&!p.y,14);
    p.x=xpos+width-3;p.y=ypos+height-3;
    need(ScreenToClient(w,&p),15);
    need(p.x==(int)width-5&&p.y==(int)height-25-DY,16);
    need(IsZoomed(w)==(int)zoomed,17);need(!IsIconic(w),18);
    need(!IsZoomed(child),19);need(!IsZoomed(99),19);
}
static void verifychild(HWND w,unsigned cw,unsigned ch)
{
    RECT r;POINT p;
    need(GetClientRect(child,&r),20);
    need(r.right==(int)cw-2&&r.bottom==(int)ch-2,21);
    p.x=xpos+15;p.y=ypos+43+DY;
    need(ScreenToClient(child,&p),22);need(!p.x&&!p.y,23);
    p.x=12;p.y=20;need(ChildWindowFromPoint(w,p)==child,24);
    p.x=12+cw;p.y=20;need(ChildWindowFromPoint(w,p)==w,25);
    need(GetFocus()==child,26);
}
static void text(const char *s,unsigned n,DWORD selection)
{
    got[15]='!';need(GetWindowTextA(child,got,sizeof got)==n,27);
    need(!lstrcmpA(got,s)&&got[15]=='!',28);
    first=last=0xffffffffu;
    SendMessageA(child,EM_GETSEL,(WPARAM)&first,(LPARAM)&last);
    need(first==selection&&last==selection,29);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        child=CreateWindowExA(0,"EDIT","Alpha",EDIT_STYLE,12,20,180,78,w,EDIT_ID,module,0);
        need(child!=0,30);return 0;
    }
#ifdef BOX_OWNER
    if(m==0x0112u&&(wp==0xf030u||wp==0xf120u)){
        unsigned before=paints;
        need(LOWORD(lp)>=xpos+width-40u&&LOWORD(lp)<xpos+width-24u&&
             HIWORD(lp)>=ypos+3u&&HIWORD(lp)<ypos+19u,69);
        need(GetFocus()==child,70);
        ++commands;
        if(commands==1){
            /* The guest receives the real command and may veto it. */
            need(wp==0xf030u&&!phase&&!zoomed&&sizes==1,71);
            InvalidateRect(w,0,FALSE);return 0;
        }
        if(commands==2){
            need(wp==0xf030u&&!phase,72);
            phase=zoomed=1;xpos=ypos=0;width=640;height=480;
            need(DefWindowProc(w,m,wp,lp)==0,73);
            need(sizes==2&&paints>before&&paint_phase==phase,74);
            client(w);verifychild(w,width-52,96);text("Alpha",5,5);return 0;
        }
        if(commands==3){
            need(wp==0xf120u&&phase==1,75);
            /* Real preflight refusal: child does not fit the saved owner. */
            need(DefWindowProc(w,m,wp,lp)==0&&sizes==2&&IsZoomed(w),76);
            client(w);verifychild(w,width-52,96);
            InvalidateRect(w,0,FALSE);return 0;
        }
        need(commands==4&&wp==0xf120u&&phase==1,77);
        phase=2;zoomed=0;xpos=SX;ypos=SY;width=SW;height=SH;
        need(DefWindowProc(w,m,wp,lp)==0,78);
        need(sizes==3&&paints>before&&paint_phase==phase,79);
        client(w);verifychild(w,180,78);text("Alpha",5,5);return 0;
    }
#endif
    if(m==WM_SIZE){
        need(wp==(zoomed?2u:0u),31);
        need(LOWORD(lp)==width-4u,32);need(HIWORD(lp)==height-24u-DY,32);client(w);
        if(sizes==1){
            need(phase==1&&zoomed,33);verifychild(w,180,78);
            need(!ShowWindow(w,9),34);
            need(!MoveWindow(w,0,0,320,230,TRUE),35);
            need(MoveWindow(child,12,20,width-52,96,TRUE),36);
            verifychild(w,width-52,96);text("Alpha",5,5);
        }else if(sizes==2){
            need(phase==2&&!zoomed,37);verifychild(w,120,64);
            need(!ShowWindow(w,3),38);
            need(MoveWindow(child,12,20,180,78,TRUE),39);
            verifychild(w,180,78);text("Alpha",5,5);
        }else need(!sizes,40);
        ++sizes;return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HGDIOBJ old;
        COLORREF color=phase==0?RGB(255,87,87):phase==1?RGB(87,255,255):
                      phase==2?RGB(255,87,255):phase==3?RGB(87,255,87):RGB(255,255,87);
#ifdef BOX_OWNER
        if((commands==1&&phase==0)||(commands==3&&phase==1))color=RGB(255,255,87);
#endif
        HBRUSH b=CreateSolidBrush(color);
        unsigned cw=width-4,ch=height-24-DY;
        need(d&&b,41);need(ps.rcPaint.right==(int)cw&&ps.rcPaint.bottom==(int)ch,42);
        need(!ShowWindow(w,zoomed?9u:3u),43);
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
    "ZoomOwner"};
void entry(void)
{
    HWND w;MSG msg;
#ifndef BOX_OWNER
    unsigned before;
#endif
    cls.hInstance=module=GetModuleHandleA(0);need(RegisterClass(&cls),52);
    w=CreateWindow("ZoomOwner","Owned maximize witness",WS_CAPTION|WS_SYSMENU
#ifdef BOX_OWNER
                   |WS_MAXIMIZEBOX
#endif
                   ,
                   SX,SY,SW,SH,0,0,module,0);
    need(w&&sizes==1,53);need(!IsZoomed(w),54);
    need(!ShowWindow(w,3),54);need(sizes==1&&!IsZoomed(w),55);
    ShowWindow(w,5);need(UpdateWindow(w)&&SetFocus(child)==w,56);
    SendMessageA(child,EM_SETSEL,5,5);text("Alpha",5,5);
    client(w);verifychild(w,180,78);
    while(GetMessage(&msg,0,0,0)>0){
        TranslateMessage(&msg);DispatchMessage(&msg);
        if(msg.hwnd==child&&msg.message==WM_KEYDOWN){
#ifdef BOX_OWNER
            if(msg.wParam==0x74u&&phase==1){
                need(commands==3&&IsZoomed(w),80);
                need(MoveWindow(child,12,20,120,64,TRUE),81);
                verifychild(w,120,64);
            }else
#else
            if(msg.wParam==0x70u&&phase==0){
                before=paints;phase=zoomed=1;xpos=ypos=0;width=640;height=480;
                need(ShowWindow(w,3),57);
                need(sizes==2&&paints>before&&paint_phase==phase,58);
                client(w);verifychild(w,width-52,96);text("Alpha",5,5);
                need(ShowWindow(w,3),59);need(sizes==2&&IsZoomed(w),59);
                need(!ShowWindow(w,6),60);need(!IsIconic(w)&&IsZoomed(w),60);
                need(!MoveWindow(w,0,0,320,220,TRUE),61);client(w);
            }else if(msg.wParam==0x74u&&phase==1){
#ifndef FULL_OWNER
                need(!ShowWindow(w,9),62);need(sizes==2&&IsZoomed(w),62);
#endif
                client(w);verifychild(w,width-52,96);
                need(MoveWindow(child,12,20,120,64,TRUE),63);
                before=paints;phase=2;zoomed=0;xpos=SX;ypos=SY;width=SW;height=SH;
                need(ShowWindow(w,9),64);
                need(sizes==3&&paints>before&&paint_phase==phase,65);
                client(w);verifychild(w,180,78);text("Alpha",5,5);
            }else
#endif
            if(msg.wParam==27){
                need(phase==FINISH&&sizes==3&&updates==1&&changes==1,66);
#ifdef WITH_MENU
                need(menus==1,67);
#endif
                DestroyWindow(child);DestroyWindow(w);need(!IsZoomed(w),68);
            }
        }
    }
#ifdef BOX_OWNER
    need(commands==4&&phase==FINISH&&sizes==3&&updates==1&&changes==1,82);
#endif
    ExitProcess((UINT)msg.wParam);
}
