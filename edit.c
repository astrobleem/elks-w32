/* Original PE32 child EDIT witness; no external text source or OS access. */
#include "win32.h"
#define WM_CHAR 0x102u
#define WM_COMMAND 0x111u
#define WM_INITMENUPOPUP 0x117u
#define EN_UPDATE 0x400u
#define EN_CHANGE 0x300u
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 113u
extern int WINAPI GetWindowTextA(HWND,char*,int);
extern BOOL WINAPI SetWindowTextA(HWND,const char*);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI SetFocus(HWND);
extern int WINAPI GetDlgCtrlID(HWND);
extern int WINAPI lstrcmpA(const char*,const char*);
#ifdef WITH_MENU
extern HANDLE WINAPI GetMenu(HWND);
extern HANDLE WINAPI GetSubMenu(HANDLE,int);
static HANDLE popup;
static unsigned menu_open,menu_command;
#endif
static HWND child;
static HINSTANCE module;
static unsigned changes,updates,downs,characters;
static const char *const expected[]={
    "Alpha","Alphab","Alphabc","Alphab","Alphab\r\n",
    "Alphab\r\nd","Alphab\r\ned","Alphab\r\ne"
};
static const unsigned keys[]={0x23,'B','C',8,13,'D',0x25,'E',0x27,8};
static unsigned charsteps[]={ 'b','c',8,13,'d','e',8 };
static char oversized[257];
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    char buf[32];
    if(m==WM_CREATE) {
        RECT r;
        unsigned i;
        child=CreateWindowExA(0,"EDIT","",
#ifdef BAD_EDIT_STYLE
                              EDIT_STYLE|0x100000u,
#else
                              EDIT_STYLE,
#endif
                              12,20,220,96,w,EDIT_ID,module,NULL);
        if(!child||child==w||GetDlgCtrlID(child)!=EDIT_ID||GetDlgCtrlID(w)||
           !GetClientRect(child,&r)||r.left||r.top||r.right!=218||r.bottom!=94)
            ExitProcess(121);
        if(!SetWindowTextA(child,"Alpha"))ExitProcess(122);
        for(i=0;i<256;++i)oversized[i]='z';oversized[256]=0;
        if(SetWindowTextA(child,oversized)||SetWindowTextA(child,"bad\nline")||
           SetWindowTextA(777,"unknown"))ExitProcess(123);
        for(i=0;i<sizeof buf;++i)buf[i]='!';
        if(GetWindowTextA(child,buf,4)!=3||buf[0]!='A'||buf[1]!='l'||buf[2]!='p'||buf[3]||
           buf[4]!='!'||GetWindowTextA(777,buf,4)||buf[4]!='!')ExitProcess(124);
        if(GetWindowTextA(child,buf,sizeof buf)!=5||lstrcmpA(buf,expected[0]))ExitProcess(125);
#ifdef WITH_MENU
        popup=GetSubMenu(GetMenu(w),0);if(!popup)ExitProcess(161);
#endif
        return 0;
    }
#ifdef WITH_MENU
    if(m==WM_INITMENUPOPUP) {
        if(wp!=popup||lp||menu_open||changes)ExitProcess(162);
        ++menu_open;return 0;
    }
#endif
    if(m==WM_COMMAND) {
#ifdef WITH_MENU
        if(!lp) {
            if(wp!=401||menu_open!=1||menu_command||changes||GetFocus()!=child||
               GetWindowTextA(child,buf,sizeof buf)!=5||lstrcmpA(buf,expected[0]))ExitProcess(163);
            ++menu_command;return 0;
        }
        if(menu_command!=1)ExitProcess(164);
#endif
        if(LOWORD(wp)!=EDIT_ID||(HWND)lp!=child||changes>=7||GetFocus()!=child)
            ExitProcess(126);
        if(GetWindowTextA(child,buf,sizeof buf)<=0||lstrcmpA(buf,expected[changes+1]))
            ExitProcess(127);
        if(HIWORD(wp)==EN_UPDATE&&updates==changes)++updates;
        else if(HIWORD(wp)==EN_CHANGE&&updates==changes+1) {
            ++changes;InvalidateRect(w,NULL,FALSE);
            if(changes==7&&(SetFocus(w)!=child||GetFocus()!=w))ExitProcess(128);
        } else ExitProcess(129);
        return 0;
    }
    if(m==WM_PAINT) {
        PAINTSTRUCT ps;
        HDC d=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        if(!d||!b)ExitProcess(130);
        old=SelectObject(d,b);
        if(!old||!PatBlt(d,12,130,8*(changes+1),12,PATCOPY)||SelectObject(d,old)!=b||
           !DeleteObject(b)||!EndPaint(w,&ps))ExitProcess(131);
        return 0;
    }
    if(m==WM_KEYDOWN&&wp==27) {
#ifdef WITH_MENU
        if(menu_open!=1||menu_command!=1)ExitProcess(165);
#endif
        if(changes!=7||updates!=7||downs!=10||characters!=7||GetFocus()!=w||
           GetWindowTextA(child,buf,sizeof buf)!=9||lstrcmpA(buf,expected[7])||
           !DestroyWindow(child)||GetDlgCtrlID(child)||GetWindowTextA(child,buf,sizeof buf)||
           GetFocus()!=w)ExitProcess(132);
        DestroyWindow(w);return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,
#ifdef WITH_MENU
    (const char *)1,
#else
    0,
#endif
    "EditWitness"};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=module=GetModuleHandleA(NULL);
    if(!RegisterClass(&cls))ExitProcess(133);
    w=CreateWindow("EditWitness","Owned multiline edit",WS_CAPTION|WS_SYSMENU,
                   88,74,280,220,NULL,NULL,module,NULL);
    if(!w)ExitProcess(134);
    ShowWindow(w,5);
    if(!UpdateWindow(w)||GetFocus()!=w||SetFocus(child)!=w||GetFocus()!=child||
       SetFocus(w)!=child||GetFocus()!=w)ExitProcess(135);
    while(GetMessage(&m,NULL,0,0)>0) {
        if(m.hwnd==child) {
            if(m.message==WM_KEYDOWN) {
                if(downs>=10||m.wParam!=keys[downs]||GetFocus()!=child)ExitProcess(136);
                ++downs;
            } else if(m.message==WM_CHAR) {
                if(characters>=7||m.wParam!=charsteps[characters]||GetFocus()!=child)ExitProcess(137);
                ++characters;
            } else ExitProcess(138);
        }
        TranslateMessage(&m);DispatchMessage(&m);
    }
    ExitProcess((UINT)m.wParam);
}
