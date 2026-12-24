/* Independent actual default owner geometry and supported state witness. */
#include "win32.h"
#define CW_DEFAULT ((int)0x80000000u)
#define WM_NCCREATE 0x0081u
#define SIZE_RESTORED 0u
#define SIZE_MINIMIZED 1u
#define SW_MINIMIZE 6
#define SW_RESTORE 9
#define EDIT_STYLE 0x508010c4u
extern BOOL WINAPI ScreenToClient(HWND,POINT*);
typedef struct {
    DWORD param,instance,menu,parent;
    int cy,cx,y,x;
    DWORD style;
    const char *title,*class_name;
    DWORD exstyle;
} CS;
static unsigned ex,ey,ew,eh,creates,phase;
static volatile unsigned sizes;
static DWORD wanted_style;
static HINSTANCE module;
static HWND owner;
static void __attribute__((noinline)) need(int ok,unsigned code){if(!ok)ExitProcess(code);}
static void geometry(HWND w)
{
    RECT r;POINT p;
    need(GetClientRect(w,&r),10);
    need(!r.left&&!r.top,11);need(r.right==(int)ew-4&&r.bottom==(int)eh-24,12);
    p.x=ex+2;p.y=ey+22;
    need(ScreenToClient(w,&p)&&!p.x&&!p.y,13);
    p.x=ex+ew-3;p.y=ey+eh-3;
    need(ScreenToClient(w,&p),14);
    need(p.x==(int)ew-5&&p.y==(int)eh-25,15);
}
static void structure(HWND w,const CS *cs)
{
    need(cs->instance==module,16);need(!cs->param&&!cs->menu&&!cs->parent&&!cs->exstyle,17);
    need(cs->x==(int)ex&&cs->y==(int)ey,18);
    need(cs->cx==(int)ew&&cs->cy==(int)eh,19);
    need(cs->style==wanted_style,20);
    geometry(w);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_NCCREATE){owner=w;structure(w,(const CS*)lp);++creates;return DefWindowProcA(w,m,wp,lp);}
    if(m==WM_CREATE){
        need(owner==w&&creates==1,21);structure(w,(const CS*)lp);++creates;
#ifdef BAD_CHILD
        CreateWindowExA(0,"EDIT","No default child",EDIT_STYLE,CW_DEFAULT,0,CW_DEFAULT,0,w,1,module,0);
        ExitProcess(99);
#endif
        return 0;
    }
    if(m==WM_SIZE){
        if(sizes==1){
            need(wp==SIZE_MINIMIZED,24);need(!lp,24);need(IsIconic(w),24);
        }else{
            if(sizes!=0)need(sizes==2,22);
            need(wp==SIZE_RESTORED,22);need(!IsIconic(w),22);
            need(LOWORD(lp)==ew-4u,23);need(HIWORD(lp)==eh-24u,23);
            geometry(w);
        }
        ++sizes;return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HGDIOBJ old;
        HBRUSH b=CreateSolidBrush(phase==2?RGB(87,255,255):RGB(255,87,87));
        need(!IsIconic(w)&&d&&b,25);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,12,36,18,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),26);
        return 0;
    }
#ifdef DEF_POS
    if(m==WM_KEYDOWN&&wp=='A'){
        need(!phase&&sizes==1,27);phase=1;
        need(ShowWindow(w,SW_MINIMIZE)&&sizes==2&&IsIconic(w),28);
        need(SetTimer(w,1,2000,0),29);return 0;
    }
    if(m==WM_TIMER){
        need(phase==1&&IsIconic(w)&&KillTimer(w,1),30);phase=2;
        need(ShowWindow(w,SW_RESTORE)&&sizes==3&&!IsIconic(w),31);
        geometry(w);need(UpdateWindow(w),32);return 0;
    }
#endif
    if(m==WM_KEYDOWN&&wp==27){
#ifdef DEF_POS
        need(phase==2&&sizes==3,33);
#else
        need(!phase&&sizes==1,33);
#endif
        need(DestroyWindow(w),34);return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProcA(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"DefaultOwner"};
void entry(void)
{
    HWND w;MSG msg;
    int x=CW_DEFAULT,y=0,width=CW_DEFAULT,height=0;
    wanted_style=WS_CAPTION|WS_SYSMENU;
    cls.hInstance=module=GetModuleHandleA(0);
    need(RegisterClassA(&cls),35);
#if defined(BAD_STYLE)
    wanted_style=BAD_STYLE;
#elif defined(BAD_Y)
    x=10;y=CW_DEFAULT;
#elif defined(BAD_H)
    width=280;height=CW_DEFAULT;
#elif defined(BAD_OFF)
    x=513;
#elif defined(BAD_CHILD)
    x=ex=88;y=ey=74;width=ew=280;height=eh=220;
#elif defined(DEF_POS)
    need(GetSystemMetrics(0)==640&&GetSystemMetrics(1)==480,36);
    y=0x7fffffff;width=280;height=220;ex=80;ey=60;ew=280;eh=220;
    wanted_style=WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
#elif defined(DEF_SIZE)
    need(GetSystemMetrics(0)==640&&GetSystemMetrics(1)==480,36);
    x=37;y=53;height=0x7fffffff;ex=37;ey=53;ew=603;eh=427;
#else
    need(GetSystemMetrics(0)==640&&GetSystemMetrics(1)==480,36);
    ex=80;ey=60;ew=560;eh=420;
#endif
    w=CreateWindow("DefaultOwner","Fixed default owner",wanted_style,x,y,width,height,0,0,module,0);
#if defined(BAD_STYLE)||defined(BAD_Y)||defined(BAD_H)||defined(BAD_OFF)||defined(BAD_CHILD)
    ExitProcess(98);
#endif
    need(w&&w==owner&&creates==2&&sizes==1,37);geometry(w);
    need(!ShowWindow(w,5),38);need(UpdateWindow(w),39);geometry(w);
    while(GetMessageA(&msg,0,0,0)>0)DispatchMessageA(&msg);
    ExitProcess(0);
}
