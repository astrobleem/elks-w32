/* Original PE32 witness for the synchronous, owned EDIT message subset. */
#include "win32.h"
#define WM_COMMAND 0x0111u
#define WM_SETTEXT 0x000cu
#define WM_GETTEXT 0x000du
#define WM_GETTEXTLENGTH 0x000eu
#define EM_GETMODIFY 0x00b8u
#define EM_SETMODIFY 0x00b9u
#define EM_GETLINECOUNT 0x00bau
#define EM_LINEINDEX 0x00bbu
#define EM_LINELENGTH 0x00c1u
#define EM_GETLINE 0x00c4u
#define EM_LINEFROMCHAR 0x00c9u
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 114u
extern LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI SetFocus(HWND);
extern int WINAPI lstrcmpA(const char*,const char*);
static HWND child;
static HINSTANCE module;
static unsigned phase,updates,changes;
static char got[16];
static char cap[8];
static __attribute__((noinline)) void put(volatile char *p,char v){*p=v;}
static DWORD msg(UINT m,WPARAM wp,LPARAM lp)
{
    return (DWORD)SendMessageA(child,m,wp,lp);
}
static void need(int truth,UINT code){if(!truth)ExitProcess(code);}
static void exact(const char *s,unsigned len)
{
    got[15]='!';
    need(msg(WM_GETTEXTLENGTH,0,0)==len,30);
    need(msg(WM_GETTEXT,sizeof got,(LPARAM)got)==len&&!lstrcmpA(got,s)&&got[15]=='!',31);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE) {
        child=CreateWindowExA(0,"EDIT","",EDIT_STYLE,12,20,220,96,w,EDIT_ID,module,NULL);
        need(!!child,32);
        need(msg(EM_GETLINECOUNT,0,0)==1&&msg(EM_LINEINDEX,0,0)==0&&
             msg(EM_LINEINDEX,1,0)==0xffffffffu&&msg(EM_LINELENGTH,0,0)==0&&
             !msg(EM_GETMODIFY,0,0),33);
        need(msg(WM_SETTEXT,0,(LPARAM)"A\r\nBeta")==1,34);
        exact("A\r\nBeta",7);
        need(!msg(WM_SETTEXT,0,(LPARAM)"bad\n")&&msg(WM_GETTEXT,0,0)==0,35);
        got[4]='!';need(msg(WM_GETTEXT,4,(LPARAM)got)==3&&got[0]=='A'&&got[1]==13&&
                       got[2]==10&&!got[3]&&got[4]=='!',36);
        need(msg(EM_GETLINECOUNT,0,0)==2&&msg(EM_LINEINDEX,1,0)==3&&
             msg(EM_LINEINDEX,0xffffffffu,0)==0&&msg(EM_LINEINDEX,2,0)==0xffffffffu,37);
        need(msg(EM_LINEFROMCHAR,1,0)==0&&msg(EM_LINEFROMCHAR,2,0)==0&&
             msg(EM_LINEFROMCHAR,3,0)==1&&msg(EM_LINEFROMCHAR,7,0)==1&&
             msg(EM_LINELENGTH,2,0)==1&&msg(EM_LINELENGTH,3,0)==4&&
             msg(EM_LINELENGTH,8,0)==0&&msg(EM_LINELENGTH,0xffffffffu,0)==1,38);
        put(cap,2);put(cap+1,0);put(cap+2,'!');put(cap+3,'!');
        need(msg(EM_GETLINE,1,(LPARAM)cap)==2&&cap[0]=='B'&&cap[1]=='e'&&
             cap[2]=='!'&&cap[3]=='!',39);
        put(cap,0);put(cap+1,0);put(cap+2,'!');
        need(!msg(EM_GETLINE,1,(LPARAM)cap),40);
        need(cap[0]==0,60);need(cap[1]==0,61);need(cap[2]=='!',62);
        need(!msg(EM_GETLINE,5,0),63);
        put(got,'!');put(got+1,'!');
        need(!msg(WM_GETTEXT,1,(LPARAM)got)&&!got[0]&&got[1]=='!',41);
        msg(EM_SETMODIFY,1,0);need(msg(EM_GETMODIFY,0,0)==1,42);
        msg(EM_SETMODIFY,0,0);need(!msg(EM_GETMODIFY,0,0),43);
#ifdef BAD_HANDLE
        /* The main owned caption now supports this text message; a foreign
           full-width token must still refuse without aliasing HWND_ONE. */
        SendMessageA((HWND)0x10001u,WM_GETTEXTLENGTH,0,0);ExitProcess(98);
#elif defined(BAD_MESSAGE)
        msg(0x0400u,0,0);ExitProcess(98);
#elif defined(BAD_BUFFER)
        msg(WM_GETTEXT,8,0);ExitProcess(98);
#endif
        return 0;
    }
    if(m==WM_COMMAND) {
        need(LOWORD(wp)==EDIT_ID&&(HWND)lp==child&&GetFocus()==child,44);
        need(msg(EM_GETMODIFY,0,0)==1&&msg(EM_LINEINDEX,1,0)==4,45);
        exact("Ab\r\nBeta",8);
        if(HIWORD(wp)==EN_UPDATE&&!updates){++updates;return 0;}
        if(HIWORD(wp)==EN_CHANGE&&updates==1&&!changes){
            ++changes;phase=1;msg(EM_SETMODIFY,0,0);
            InvalidateRect(w,NULL,FALSE);return 0;
        }
        ExitProcess(46);
    }
    if(m==WM_PAINT) {
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        HBRUSH brush=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&brush,47);old=SelectObject(d,brush);
        need(old&&PatBlt(d,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(d,old)==brush&&
             DeleteObject(brush)&&EndPaint(w,&ps),48);
        return 0;
    }
    if(m==WM_KEYDOWN&&wp==27) {
        need(phase==2&&updates==1&&changes==1&&!msg(EM_GETMODIFY,0,0)&&DestroyWindow(child),49);
        DestroyWindow(w);return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"EditMessages"};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=module=GetModuleHandleA(NULL);
    need(RegisterClass(&cls)!=0,50);
    w=CreateWindow("EditMessages","Owned EDIT messages",WS_CAPTION|WS_SYSMENU,
                   88,74,280,220,NULL,NULL,module,NULL);
    need(!!w,51);ShowWindow(w,5);
    need(UpdateWindow(w)&&SetFocus(child)==w,52);
    while(GetMessage(&m,NULL,0,0)>0) {
        TranslateMessage(&m);DispatchMessage(&m);
        if(m.hwnd==child&&m.message==WM_KEYDOWN&&m.wParam==0x28u) {
            need(phase==1&&msg(EM_LINEFROMCHAR,0xffffffffu,0)==1&&
                 msg(EM_LINEINDEX,0xffffffffu,0)==4&&msg(EM_LINELENGTH,0xffffffffu,0)==4&&
                 !msg(EM_GETMODIFY,0,0),53);
            phase=2;need(SetFocus(w)==child,54);InvalidateRect(w,NULL,FALSE);
        }
    }
    ExitProcess((UINT)m.wParam);
}
