/* Independently authored PE32 witness: bounded owned EDIT selection. */
#include "win32.h"
#define WM_COMMAND 0x0111u
#define WM_GETTEXT 0x000du
#define WM_GETTEXTLENGTH 0x000eu
#define EM_GETSEL 0x00b0u
#define EM_SETSEL 0x00b1u
#define EM_GETMODIFY 0x00b8u
#define EM_SETMODIFY 0x00b9u
#define EM_LINELENGTH 0x00c1u
#define EM_REPLACESEL 0x00c2u
#define EM_LINEFROMCHAR 0x00c9u
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 115u
extern LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI SetFocus(HWND);
extern int WINAPI lstrcmpA(const char*,const char*);
static HWND child;
static HINSTANCE module;
static unsigned phase,updates,changes;
static DWORD first,last;
static char got[32];
static DWORD msg(UINT m,WPARAM wp,LPARAM lp)
{
    return (DWORD)SendMessageA(child,m,wp,lp);
}
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static void sel(DWORD a,DWORD b)
{
    DWORD packed=(b<<16)|a;
    first=last=0xffffffffu;
    need(msg(EM_GETSEL,(WPARAM)&first,(LPARAM)&last)==packed,70);
    need(first==a&&last==b&&msg(EM_GETSEL,0,0)==packed,71);
    first=0xffffffffu;need(msg(EM_GETSEL,(WPARAM)&first,0)==packed&&first==a,72);
    last=0xffffffffu;need(msg(EM_GETSEL,0,(LPARAM)&last)==packed&&last==b,73);
}
static void exact(const char *s,unsigned len)
{
    got[31]='!';need(msg(WM_GETTEXTLENGTH,0,0)==len,74);
    need(msg(WM_GETTEXT,sizeof got,(LPARAM)got)==len&&!lstrcmpA(got,s)&&got[31]=='!',75);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE) {
        child=CreateWindowExA(0,"EDIT","Alpha\r\nBeta",EDIT_STYLE,12,20,220,96,w,EDIT_ID,module,NULL);
        need(!!child,76);sel(0,0);exact("Alpha\r\nBeta",11);
#ifdef BAD_SEL_POINTER
        msg(EM_GETSEL,(WPARAM)&first,1);ExitProcess(99);
#elif defined(BAD_SEL_BOUNDARY)
        msg(EM_SETSEL,6,7);ExitProcess(99);
#elif defined(BAD_SEL_UNDO)
        msg(EM_REPLACESEL,1,(LPARAM)"X");ExitProcess(99);
#endif
        return 0;
    }
    if(m==WM_COMMAND) {
        need(LOWORD(wp)==EDIT_ID&&(HWND)lp==child&&GetFocus()==child,77);
        need(msg(EM_GETMODIFY,0,0)==1,78);
        if(phase==0){exact("Axa\r\nBeta",9);sel(2,2);}
        else if(phase==2){exact("AQ\r\nR",5);sel(5,5);}
        else ExitProcess(79);
        if(HIWORD(wp)==EN_UPDATE&&updates==changes){++updates;return 0;}
        if(HIWORD(wp)==EN_CHANGE&&updates==changes+1){
            ++changes;++phase;InvalidateRect(w,NULL,FALSE);return 0;
        }
        ExitProcess(80);
    }
    if(m==WM_PAINT) {
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&b,81);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(d,old)==b&&
             DeleteObject(b)&&EndPaint(w,&ps),82);return 0;
    }
    if(m==WM_KEYDOWN&&wp==0x70u&&phase==4) {
        sel(0,5);need(SetFocus(child)==w,83);phase=5;InvalidateRect(w,NULL,FALSE);return 0;
    }
    if(m==WM_KEYDOWN&&wp==27) {
        need(phase==6&&updates==2&&changes==2&&DestroyWindow(child),84);
        DestroyWindow(w);return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"EditSelection"};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=module=GetModuleHandleA(NULL);need(RegisterClass(&cls)!=0,85);
    w=CreateWindow("EditSelection","Owned EDIT selection",WS_CAPTION|WS_SYSMENU,
                   88,74,280,220,NULL,NULL,module,NULL);
    need(!!w,86);ShowWindow(w,5);
    need(UpdateWindow(w)&&SetFocus(child)==w,87);
    msg(EM_SETSEL,0,0xffffffffu);sel(0,11);
    msg(EM_SETSEL,0xffffffffu,0);sel(11,11);
    msg(EM_SETSEL,4,1);sel(1,4);msg(EM_SETSEL,1,4);sel(1,4);
    need(msg(EM_LINELENGTH,0xffffffffu,0)==2&&!msg(EM_GETMODIFY,0,0),88);
    while(GetMessage(&m,NULL,0,0)>0) {
        TranslateMessage(&m);DispatchMessage(&m);
        if(m.hwnd==child&&m.message==WM_KEYDOWN) {
            if(m.wParam==0x70u&&phase==1) {
                msg(EM_SETSEL,9,1);sel(1,9);
                need(msg(EM_LINELENGTH,0xffffffffu,0)==1&&msg(EM_LINEFROMCHAR,0xffffffffu,0)==0,89);
                msg(EM_SETMODIFY,0,0);phase=2;InvalidateRect(w,NULL,FALSE);
            } else if(m.wParam==0x74u&&phase==2) {
                msg(EM_REPLACESEL,0,(LPARAM)"Q\r\nR");need(phase==3&&updates==2&&changes==2,90);
            } else if(m.wParam==0x7au&&phase==3) {
                msg(EM_SETSEL,0,0xffffffffu);sel(0,5);
                need(SetFocus(w)==child,91);phase=4;InvalidateRect(w,NULL,FALSE);
            } else if(m.wParam==0x25u&&phase==5) {
                sel(0,0);exact("AQ\r\nR",5);need(SetFocus(w)==child,92);
                phase=6;InvalidateRect(w,NULL,FALSE);
            }
        }
    }
    ExitProcess((UINT)m.wParam);
}
