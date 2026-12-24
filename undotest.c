/* Original PE32 single-operation EDIT undo witness. */
#include "win32.h"
#define WM_COMMAND 0x0111u
#define WM_SETTEXT 0x000cu
#define WM_GETTEXT 0x000du
#define WM_GETTEXTLENGTH 0x000eu
#define WM_COPY 0x0301u
#define WM_UNDO 0x0304u
#define EM_GETSEL 0x00b0u
#define EM_SETSEL 0x00b1u
#define EM_GETMODIFY 0x00b8u
#define EM_REPLACESEL 0x00c2u
#define EM_CANUNDO 0x00c6u
#define EM_UNDO 0x00c7u
#define EM_EMPTYUNDOBUFFER 0x00cdu
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 115u
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
extern LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI SetFocus(HWND);
extern int WINAPI lstrcmpA(const char*,const char*);
extern BOOL WINAPI IsClipboardFormatAvailable(UINT);
static const char original[]="Alpha\r\nBeta", cut[]="Ata", replacement[]="AQ\r\nRta";
static char got[256];
static DWORD first,last;
static HWND child;
static HINSTANCE module;
static volatile unsigned phase;
static unsigned updates,changes;
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static DWORD msg(UINT m,WPARAM wp,LPARAM lp){return (DWORD)SendMessageA(child,m,wp,lp);}
static void sel(DWORD a,DWORD b)
{
    first=last=0xffffffffu;
    need(msg(EM_GETSEL,(WPARAM)&first,(LPARAM)&last)==((b<<16)|a)&&first==a&&last==b,10);
}
static void exact(const char *s,unsigned n)
{
    need(msg(WM_GETTEXTLENGTH,0,0)==n&&msg(WM_GETTEXT,sizeof got,(LPARAM)got)==n&&!lstrcmpA(got,s),11);
}
static void notification(HWND w,WPARAM wp,LPARAM lp)
{
    need(LOWORD(wp)==EDIT_ID&&(HWND)lp==child&&GetFocus()==child,12);
    need(msg(EM_GETMODIFY,0,0)&&IsClipboardFormatAvailable(1),13);
    if(phase==0||phase==2||phase==4){exact(cut,3);sel(1,1);}
    else if(phase==1){exact(original,11);sel(1,9);}
    else if(phase==3){exact(replacement,7);sel(5,5);}
    else if(phase==5||phase==8){exact(replacement,7);sel(1,5);}
    else if(phase==7){exact("Axta",4);sel(2,2);}
    else if(phase==9){exact("AZta",4);sel(2,2);}
    else ExitProcess(14);
    need((msg(EM_CANUNDO,0,0)!=0)==(phase!=9),15);
    if(HIWORD(wp)==EN_UPDATE&&updates==changes){++updates;return;}
    if(HIWORD(wp)==EN_CHANGE&&updates==changes+1){++changes;++phase;InvalidateRect(w,NULL,FALSE);return;}
    ExitProcess(16);
}
static void command(HWND w,WPARAM wp)
{
    unsigned before=phase;
    need(GetFocus()==child,17);
    if(wp==401&&(phase==1||phase==4||phase==8)){
        need(msg(WM_UNDO,0,0)&&phase==before+1,18);
    }else if(wp==402&&(phase==2||phase==5)){
        need(msg(EM_UNDO,0,0)&&phase==before+1,19);
    }else if(wp==403&&phase==3){
        msg(EM_REPLACESEL,1,(LPARAM)"Q\r\nR");need(phase==4,20);
    }else if(wp==404&&phase==6){
        msg(EM_EMPTYUNDOBUFFER,0,0);need(!msg(EM_CANUNDO,0,0)&&!msg(WM_UNDO,0,0)&&!msg(EM_UNDO,0,0),21);
        exact(replacement,7);sel(1,5);need(updates==6&&changes==6,22);
        phase=7;InvalidateRect(w,NULL,FALSE);
    }else if(wp==403&&phase==9){
        msg(EM_REPLACESEL,0,(LPARAM)"Z");need(phase==10&&!msg(EM_CANUNDO,0,0)&&!msg(EM_UNDO,0,0),23);
    }else ExitProcess(24);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        child=CreateWindowExA(0,"EDIT",original,EDIT_STYLE,12,20,220,96,w,EDIT_ID,module,NULL);
        need(child!=0,25);
        return 0;
    }
    if(m==WM_COMMAND){
        if(lp)notification(w,wp,lp);else command(w,wp);
        return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC dc=BeginPaint(w,&ps);HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(dc&&b,26);old=SelectObject(dc,b);
        need(old&&PatBlt(dc,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(dc,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),27);
        return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,(const char*)1,"Undo"};
void entry(void)
{
    HWND w;MSG event;
    cls.hInstance=module=GetModuleHandleA(NULL);need(RegisterClass(&cls)!=0,28);
    w=CreateWindow("Undo","Owned EDIT undo",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(w!=0,29);ShowWindow(w,5);need(UpdateWindow(w)&&SetFocus(child)==w,30);
    need(!msg(EM_CANUNDO,0,0)&&!msg(EM_UNDO,0,0)&&!msg(WM_UNDO,0,0),31);
    msg(EM_SETSEL,9,1);sel(1,9);msg(WM_COPY,0,0);
    need(IsClipboardFormatAvailable(1)&&!msg(EM_CANUNDO,0,0)&&!msg(EM_GETMODIFY,0,0),32);
    while(GetMessage(&event,NULL,0,0)>0){
        TranslateMessage(&event);DispatchMessage(&event);
        if(event.hwnd==child&&event.message==WM_KEYDOWN&&event.wParam==27){
            need(phase==10&&updates==9&&changes==9,33);
            exact("AZta",4);sel(2,2);
            need(!msg(EM_CANUNDO,0,0)&&!msg(WM_UNDO,0,0)&&msg(WM_SETTEXT,0,(LPARAM)original),34);
            exact(original,11);sel(0,0);need(!msg(EM_CANUNDO,0,0)&&!msg(EM_GETMODIFY,0,0),35);
            need(IsClipboardFormatAvailable(1)&&DestroyWindow(child),36);DestroyWindow(w);
        }
    }
    ExitProcess((UINT)event.wParam);
}
