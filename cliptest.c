/* Independent PE32 in-process clipboard and genuine menu command witness. */
#include "win32.h"
#define WM_COMMAND 0x0111u
#define WM_SETTEXT 0x000cu
#define WM_GETTEXT 0x000du
#define WM_GETTEXTLENGTH 0x000eu
#define WM_CUT 0x0300u
#define WM_COPY 0x0301u
#define WM_PASTE 0x0302u
#define WM_CLEAR 0x0303u
#define EM_GETSEL 0x00b0u
#define EM_SETSEL 0x00b1u
#define EM_GETMODIFY 0x00b8u
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 115u
#define CF_TEXT 1u
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define EN_MAXTEXT 0x0501u
extern LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI SetFocus(HWND);
extern int WINAPI lstrcmpA(const char*,const char*);
extern BOOL WINAPI OpenClipboard(HWND);
extern BOOL WINAPI CloseClipboard(void);
extern BOOL WINAPI IsClipboardFormatAvailable(UINT);
extern DWORD WINAPI GetLastError(void);
static const char original[]="Alpha\r\nBeta";
static const char aftercut[]="Ata";
static const char afterclear[]="Alpha\r\n";
static const char afterpaste[]="Alpha\r\nlpha\r\nBe";
static char full[256],got[256];
static DWORD first,last;
static HWND child;
static HINSTANCE module;
static unsigned phase,action,updates,changes,limits;
enum { NO_ACTION, LIMIT, CUT, PASTE, CLEAR, PASTE_AGAIN };
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static DWORD msg(UINT m,WPARAM wp,LPARAM lp){return (DWORD)SendMessageA(child,m,wp,lp);}
static unsigned __attribute__((noinline)) byte(const volatile unsigned char *p){return *p;}
static void __attribute__((noinline)) put(volatile unsigned char *p,unsigned char ch){*p=ch;}
static void sel(DWORD a,DWORD b)
{
    first=last=0xffffffffu;
    need(msg(EM_GETSEL,(WPARAM)&first,(LPARAM)&last)==((b<<16)|a)&&first==a&&last==b,10);
}
static void exact(const char *s,unsigned n)
{
    put((unsigned char*)got+255,'!');
    need(msg(WM_GETTEXTLENGTH,0,0)==n&&msg(WM_GETTEXT,sizeof got,(LPARAM)got)==n&&
         !lstrcmpA(got,s)&&byte((const unsigned char*)got+255)=='!',11);
}
static void exact_full(void)
{
    unsigned i;
    need(msg(WM_GETTEXTLENGTH,0,0)==255&&msg(WM_GETTEXT,sizeof got,(LPARAM)got)==255,12);
    for(i=0;i<255;++i)need(byte((const unsigned char*)got+i)=='Z',13);
    need(!byte((const unsigned char*)got+255),14);
}
static void clip_state(int valid)
{
    if(valid)need(IsClipboardFormatAvailable(CF_TEXT)!=0,15);
    else need(!IsClipboardFormatAvailable(CF_TEXT),16);
    need(!IsClipboardFormatAvailable(0)&&!IsClipboardFormatAvailable(13),17);
}
static void notification(WPARAM wp,LPARAM lp)
{
    need(LOWORD(wp)==EDIT_ID&&(HWND)lp==child&&GetFocus()==child,18);
    if(action==LIMIT){
        need(HIWORD(wp)==EN_MAXTEXT&&!limits&&!updates&&!changes&&!msg(EM_GETMODIFY,0,0),19);
        exact_full();sel(0,0);++limits;return;
    }
    need(msg(EM_GETMODIFY,0,0)!=0,20);
    if(action==CUT){exact(aftercut,3);sel(1,1);}
    else if(action==PASTE){exact(original,11);sel(9,9);}
    else if(action==CLEAR){exact(afterclear,7);sel(7,7);}
    else if(action==PASTE_AGAIN){exact(afterpaste,15);sel(15,15);}
    else ExitProcess(21);
    if(HIWORD(wp)==EN_UPDATE&&updates==changes){++updates;return;}
    if(HIWORD(wp)==EN_CHANGE&&updates==changes+1){++changes;return;}
    ExitProcess(22);
}
static void command(HWND w,WPARAM wp)
{
    need(GetFocus()==child,23);
    if(wp==401&&phase==0){
        msg(WM_COPY,0,0);clip_state(1);exact(original,11);sel(1,9);
        need(!msg(EM_GETMODIFY,0,0)&&!updates&&!changes,24);
        need(OpenClipboard(w)&&!OpenClipboard(child)&&GetLastError()==5,25);
        clip_state(1);
        msg(WM_CUT,0,0);msg(WM_PASTE,0,0);msg(WM_COPY,0,0);
        exact(original,11);sel(1,9);need(!msg(EM_GETMODIFY,0,0)&&!updates&&!changes,26);
        need(CloseClipboard()&&!CloseClipboard()&&GetLastError()==1418,27);clip_state(1);
        msg(EM_SETSEL,1,1);msg(WM_COPY,0,0);msg(WM_CUT,0,0);msg(WM_CLEAR,0,0);clip_state(1);
        need(!msg(EM_GETMODIFY,0,0)&&!updates&&!changes,28);
        need(msg(WM_SETTEXT,0,(LPARAM)full),29);sel(0,0);
        action=LIMIT;msg(WM_PASTE,0,0);action=NO_ACTION;
        need(limits==1&&!updates&&!changes&&!msg(EM_GETMODIFY,0,0),30);
        exact_full();clip_state(1);
        need(msg(WM_SETTEXT,0,(LPARAM)original),31);
        msg(EM_SETSEL,9,1);sel(1,9);phase=1;
    }else if(wp==402&&phase==1){
        action=CUT;msg(WM_CUT,0,0);action=NO_ACTION;exact(aftercut,3);sel(1,1);
        need(updates==1&&changes==1,32);phase=2;
    }else if(wp==403&&phase==2){
        action=PASTE;msg(WM_PASTE,0,0);action=NO_ACTION;exact(original,11);sel(9,9);
        need(updates==2&&changes==2,33);phase=3;
    }else if(wp==404&&phase==3){
        msg(EM_SETSEL,7,11);sel(7,11);need(OpenClipboard(NULL),34);
        action=CLEAR;msg(WM_CLEAR,0,0);action=NO_ACTION;need(CloseClipboard(),35);
        exact(afterclear,7);sel(7,7);clip_state(1);need(updates==3&&changes==3,36);phase=4;
    }else if(wp==403&&phase==4){
        action=PASTE_AGAIN;msg(WM_PASTE,0,0);action=NO_ACTION;exact(afterpaste,15);sel(15,15);
        need(updates==4&&changes==4,37);phase=5;
    }else ExitProcess(38);
    need(InvalidateRect(w,NULL,FALSE)!=0,39);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        child=CreateWindowExA(0,"EDIT",original,EDIT_STYLE,12,20,220,96,w,EDIT_ID,module,NULL);
        need(child!=0,40);
#ifdef BAD_CLIP_MESSAGE
        msg(WM_COPY,1,0);ExitProcess(99);
#endif
        return 0;
    }
    if(m==WM_COMMAND){
        if(lp)notification(wp,lp);
        else command(w,wp);
        return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC dc=BeginPaint(w,&ps);HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(dc&&b,41);old=SelectObject(dc,b);
        need(old&&PatBlt(dc,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(dc,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),42);
        return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,(const char*)1,"Clipboard"};
void entry(void)
{
    HWND w;MSG event;unsigned i;
    clip_state(0);
#ifdef CLIP_EMPTY
    need(OpenClipboard(NULL)&&!IsClipboardFormatAvailable(CF_TEXT)&&CloseClipboard(),43);ExitProcess(84);
#endif
    need(!OpenClipboard(1234)&&GetLastError()==1400,44);
    need(OpenClipboard(NULL)&&!OpenClipboard(NULL)&&CloseClipboard(),45);
    for(i=0;i<255;++i)put((unsigned char*)full+i,'Z');
    cls.hInstance=module=GetModuleHandleA(NULL);need(RegisterClass(&cls)!=0,46);
    w=CreateWindow("Clipboard","Owned EDIT clipboard",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(w!=0,47);ShowWindow(w,5);need(UpdateWindow(w)&&SetFocus(child)==w,48);
    msg(WM_PASTE,0,0);exact(original,11);sel(0,0);
    need(!msg(EM_GETMODIFY,0,0)&&!updates&&!changes&&!limits,49);
    msg(EM_SETSEL,9,1);sel(1,9);
    while(GetMessage(&event,NULL,0,0)>0){
        TranslateMessage(&event);DispatchMessage(&event);
        if(event.hwnd==child&&event.message==WM_KEYDOWN&&event.wParam==27){
            need(phase==5&&updates==4&&changes==4&&limits==1,50);
            clip_state(1);need(DestroyWindow(child),51);DestroyWindow(w);
        }
    }
    clip_state(1);need(!OpenClipboard(w)&&GetLastError()==1400,52);
    need(OpenClipboard(NULL)&&IsClipboardFormatAvailable(CF_TEXT)&&CloseClipboard(),53);
    ExitProcess((UINT)event.wParam);
}
