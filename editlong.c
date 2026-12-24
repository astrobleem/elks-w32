/* Original PE32 longer EDIT witness: capacity, CRLF and actual scrolling. */
#include "win32.h"
#define WM_COMMAND 0x111u
#define EN_UPDATE 0x400u
#define EN_CHANGE 0x300u
#define EN_MAXTEXT 0x501u
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 113u
extern int WINAPI GetWindowTextA(HWND,char*,int);
extern BOOL WINAPI SetWindowTextA(HWND,const char*);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI SetFocus(HWND);
extern int WINAPI lstrcmpA(const char*,const char*);
static HWND child;
static HINSTANCE module;
static unsigned phase,updates,changes,limits;
static char line[256],got[257];
static const char lines[]="Line0\r\nLine1\r\nLine2\r\nLine3\r\nLine4\r\nLine5\r\nLine6\r\nLine7\r\nLine8";
static const char joined[]="Line0\r\nLine1\r\nLine2\r\nLine3\r\nLine4\r\nLine5\r\nLine6\r\nLine7Line8";
static int same(const char *s,unsigned n)
{
    unsigned i;
    got[256]='!';
    if(GetWindowTextA(child,got,256)!=(int)n||got[n]||got[256]!='!')return 0;
    for(i=0;i<n;++i)if(got[i]!=s[i])return 0;
    return 1;
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE) {
        unsigned i,j=0;
        for(i=0;i<255;++i) {line[i]=(char)('0'+j);if(++j==10)j=0;}
        line[255]=0;
        child=CreateWindowExA(0,"EDIT",line,EDIT_STYLE,12,20,220,96,w,EDIT_ID,module,NULL);
        if(!child||!same(line,255))ExitProcess(140);
        return 0;
    }
    if(m==WM_COMMAND) {
        UINT code=HIWORD(wp);
        if(LOWORD(wp)!=EDIT_ID||(HWND)lp!=child||GetFocus()!=child)ExitProcess(141);
        if(code==EN_MAXTEXT) {
            if(phase==0&&same(line,255)) {++phase;++limits;}
            else if(phase==3&&same(line,255)) {
                ++limits;++phase;
                if(!SetWindowTextA(child,lines)||!same(lines,sizeof lines-1))ExitProcess(142);
            } else ExitProcess(143);
            InvalidateRect(w,NULL,FALSE);return 0;
        }
        if(code==EN_UPDATE) {
            if(updates!=changes)ExitProcess(144);
            if(phase==1) {line[254]=0;if(!same(line,254))ExitProcess(145);}
            else if(phase==2) {line[254]='q';if(!same(line,255))ExitProcess(146);}
            else if(phase==4) {if(!same(joined,sizeof joined-1))ExitProcess(147);}
            else ExitProcess(148);
            ++updates;return 0;
        }
        if(code==EN_CHANGE) {
            if(updates!=changes+1)ExitProcess(149);
            if(phase==1&&!same(line,254))ExitProcess(150);
            else if(phase==2&&!same(line,255))ExitProcess(151);
            else if(phase==4&&!same(joined,sizeof joined-1))ExitProcess(152);
            ++changes;++phase;
            if(phase==5&&(SetFocus(w)!=child||GetFocus()!=w))ExitProcess(153);
            InvalidateRect(w,NULL,FALSE);return 0;
        }
        ExitProcess(154);
    }
    if(m==WM_PAINT) {
        PAINTSTRUCT ps;
        HDC d=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        if(!d||!b)ExitProcess(155);
        old=SelectObject(d,b);
        if(!old||!PatBlt(d,12,130,8*(phase+1),12,PATCOPY)||SelectObject(d,old)!=b||
           !DeleteObject(b)||!EndPaint(w,&ps))ExitProcess(156);
        return 0;
    }
    if(m==WM_KEYDOWN&&wp==27) {
        if(phase!=5||updates!=3||changes!=3||limits!=2||!same(joined,sizeof joined-1)||
           !DestroyWindow(child)||GetFocus()!=w)ExitProcess(157);
        DestroyWindow(w);return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"EditLong"};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=module=GetModuleHandleA(NULL);
    if(!RegisterClass(&cls))ExitProcess(158);
    w=CreateWindow("EditLong","Edit capacity and scrolling",WS_CAPTION|WS_SYSMENU,
                   88,74,280,220,NULL,NULL,module,NULL);
    if(!w)ExitProcess(159);
    ShowWindow(w,5);
    if(!UpdateWindow(w)||SetFocus(child)!=w||GetFocus()!=child)ExitProcess(160);
    while(GetMessage(&m,NULL,0,0)>0){TranslateMessage(&m);DispatchMessage(&m);}
    ExitProcess((UINT)m.wParam);
}
