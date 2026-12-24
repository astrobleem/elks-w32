/* Original class-menu PE32: actual mouse-driven dropdowns and command state. */
#include "win32.h"
#define WM_INITMENUPOPUP 0x117u
#define WM_COMMAND 0x111u
#define MF_BYPOSITION 0x400u
#define MF_GRAYED 1u
#define MF_CHECKED 8u
typedef struct {
    UINT cbSize,style;LRESULT (WINAPI *proc)(HWND,UINT,WPARAM,LPARAM);
    int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HANDLE hIcon,hCursor;
    HBRUSH hbrBackground;const char *menu,*className;HANDLE iconSmall;
} WNDCLASSEX;
extern unsigned short WINAPI RegisterClassExA(const WNDCLASSEX*);
extern HANDLE WINAPI LoadCursorA(HINSTANCE,const char*);
extern HANDLE WINAPI GetMenu(HWND);
extern HANDLE WINAPI GetSubMenu(HANDLE,int);
extern UINT WINAPI EnableMenuItem(HANDLE,UINT,UINT);
extern DWORD WINAPI CheckMenuItem(HANDLE,UINT,UINT);
extern HANDLE WINAPI LoadAcceleratorsA(HINSTANCE,const char*);
extern int WINAPI TranslateAcceleratorA(HWND,HANDLE,const MSG*);
static HANDLE bar,actions,options;
static unsigned disabled_accel,enabled_accel;
static unsigned phase,open_actions,open_options,commands;
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE) {
        RECT r;
        bar=GetMenu(w);actions=GetSubMenu(bar,0);options=GetSubMenu(bar,1);
        if(!bar||!actions||!options||actions==options||GetSubMenu(bar,2)||GetSubMenu(actions,0)||
           GetMenu(777)||!GetClientRect(w,&r)||r.left||r.top||r.right!=276||r.bottom!=158)
            ExitProcess(101);
        if(CheckMenuItem(bar,401,MF_CHECKED)!=MF_CHECKED||
           EnableMenuItem(actions,1,MF_BYPOSITION|MF_GRAYED)!=MF_GRAYED||
           CheckMenuItem(options,0,MF_BYPOSITION)||EnableMenuItem(bar,999,0)!=0xffffffffu)
            ExitProcess(102);
        return 0;
    }
    if(m==WM_INITMENUPOPUP) {
        if(wp==actions&&!lp) {
            ++open_actions;
            /* Real dynamic state changes just before the second popup maps. */
            if(open_actions==2) {
                if(phase!=2||CheckMenuItem(actions,0,MF_BYPOSITION)!=MF_CHECKED||
                   EnableMenuItem(bar,402,0)!=MF_GRAYED)ExitProcess(105);
            }
        } else if(wp==options&&lp==1)++open_options;
        else ExitProcess(103);
        return 0;
    }
    if(m==WM_COMMAND) {
        if(lp)ExitProcess(104);
        if(HIWORD(wp)) {
            if(HIWORD(wp)!=1||LOWORD(wp)!=402||phase!=3)ExitProcess(104);
            phase=4;++commands;InvalidateRect(w,NULL,FALSE);return 0;
        }
        if(wp==401&&phase==0&&open_actions==1)phase=1;
        else if(wp==501&&phase==1&&open_options==1) {
            if(CheckMenuItem(options,501,MF_CHECKED))ExitProcess(105);
            phase=2;
        } else if(wp==402&&phase==2&&open_actions==2)phase=3;
        else ExitProcess(106);
        ++commands;InvalidateRect(w,NULL,FALSE);return 0;
    }
    if(m==WM_PAINT) {
        PAINTSTRUCT ps;
        HDC d=BeginPaint(w,&ps);
        COLORREF color=phase==0?RGB(255,87,87):phase==1?RGB(87,255,255):
                       phase==2?RGB(255,87,255):phase==3?RGB(255,255,87):RGB(87,255,87);
        HBRUSH b=CreateSolidBrush(color);HGDIOBJ old;
        if(!d||!b)ExitProcess(107);
        old=SelectObject(d,b);
        if(!old||!PatBlt(d,142,20,70,50,PATCOPY)||SelectObject(d,old)!=b||
           !DeleteObject(b)||!EndPaint(w,&ps))ExitProcess(108);
        return 0;
    }
    if(m==WM_KEYDOWN&&wp==27) {
        if(phase!=4||commands!=4||open_actions!=2||open_options!=2||disabled_accel!=1||enabled_accel!=1)ExitProcess(109);
        DestroyWindow(w);return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASSEX cls={48,0,proc,0,0,0,0,0,6,(const char*)1,"MenuWitness",0};
void entry(void)
{
    HWND w;MSG m;HANDLE accel;
    cls.hInstance=GetModuleHandleA(NULL);
    cls.hCursor=LoadCursorA(0,(const char*)32512);
    accel=LoadAcceleratorsA(cls.hInstance,(const char*)2);
    if(!accel||!cls.hCursor||!RegisterClassExA(&cls))ExitProcess(110);
    w=CreateWindow("MenuWitness","Resource menu",WS_CAPTION|WS_SYSMENU,
                   88,74,280,200,NULL,NULL,cls.hInstance,NULL);
    if(!w)ExitProcess(111);
    ShowWindow(w,5);
    if(!UpdateWindow(w))ExitProcess(112);
    while(GetMessage(&m,NULL,0,0)>0) {
        unsigned before=commands;
        if(TranslateAcceleratorA(w,accel,&m)) {
            if(m.message!=WM_KEYDOWN||m.wParam!=0x74u)ExitProcess(113);
            if(!before&&!commands)++disabled_accel;
            else if(before==3&&commands==4)++enabled_accel;
            else ExitProcess(114);
        } else {TranslateMessage(&m);DispatchMessage(&m);}
    }
    ExitProcess((UINT)m.wParam);
}
